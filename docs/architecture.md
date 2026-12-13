# Architecture

MicroAgent runs on one thread. The selected output supplies the trigger and delivery behavior. Every trigger uses the same process, collector, normalization, and encoder path. Buffers belong to the current collection and delivery path. MicroAgent's core has no explicit heap allocation or persistent sample cache. libc and libmicrohttpd can allocate internally.

## Process identity and sampling

Without a target setting, MicroAgent monitors itself. A fixed PID must identify a live process at startup. MicroAgent records both the PID and the start time from `/proc/PID/stat` to distinguish a process from a later process that reuses its PID. Zombies and dead process states are excluded.

Name-based discovery scans visible procfs processes for an exact match to the Linux `comm` name. It requires exactly one verified live match. A known target is reused while its identity is valid. When it is lost, the next sampling attempt can discover a new match. Until discovery succeeds, there is no sample.

```mermaid
flowchart TD
    A["Collection trigger"] --> B["Check PID, start time, and live state"]
    B --> C{"Current target valid?"}
    C -->|"Yes"| E["Validated initial observation"]
    C -->|"No, fixed PID"| X["Report process termination"]
    C -->|"No, name target"| D["Scan procfs for one verified live comm match"]
    D -->|"One match"| E
    D -->|"Zero or multiple matches"| U["Metrics unavailable"]
    E --> F["Enabled collectors: STAT reuses observation, others read procfs"]
    F --> G["Normalize usable metric groups"]
    G -->|"No usable group"| W["Collection failed"]
    G -->|"Usable groups"| H{"Final identity check passes?"}
    H -->|"No"| U
    H -->|"Yes"| I["Encode valid metric values"]
```

The initial STAT observation is a collection context. It supplies identity and the STAT metric fields when that collector is enabled. Other collectors read their own procfs sources. Missing fields are omitted where a collector can return partial results. A failed collector or normalization step omits its group. If the final identity check fails, the current result is discarded as unavailable. A later trigger can observe fixed-PID termination or rediscover a name target. Disabling STAT metrics still leaves the identity reads in place.

## Trigger and delivery

```mermaid
flowchart TD
    A["Selected output descriptor"] --> B{"Trigger type"}
    B -->|"Periodic"| C["Scheduler triggers collection"]
    B -->|"Request-driven"| D["External event loop receives eligible scrape"]
    C --> E["Shared collection and encoding"]
    D --> E
    E --> F{"Deliver successful sample through selected output"}
    F -->|"http-push"| G["Send HTTP POST"]
    F -->|"stdout"| H["Write sample"]
    F -->|"http-pull"| I["Queue HTTP response"]
```

HTTP Pull uses libmicrohttpd in external event-loop mode with signal-aware waiting. It has no internal polling thread, periodic collection, or periodic idle wakeup. An eligible request triggers a fresh sample. Push and STDOUT take samples on scheduler cycles instead. Their fixed-PID monitoring ends when a cycle detects termination. Pull checks the target on a scrape and delivers a terminal response as described in the [usage reference](usage.md#http-pull).

The encoder calculates scratch-buffer capacity from the configured labels and enabled metric groups, subject to a 128 KiB ceiling. Its label scratch space is reused within an encoding pass. The caller-owned output buffer is reused across samples. Pull uses a library-owned copy of the encoded bytes for each active response, so a later scrape can reuse the scratch buffer safely.

## Output and configuration registry

```mermaid
flowchart LR
    A["Independent output build flags"] --> B["Ordered registry of compiled outputs"]
    B --> C["Option tables owned by compiled modules"]
    D["Common option table"] --> E["Shared option processing"]
    C --> E
    B --> F["Available outputs and first enabled default"]
    F --> E
    E --> G["Defaults, then environment, then CLI"]
    E --> H["Help for this build"]
    G --> I["config_t with one selected descriptor"]
```

The configuration layer owns common options. Push and Pull each own their module-specific storage, definitions, and validators. STDOUT has no private settings. Defaults, environment loading, CLI parsing, validation, and help use the same option tables. The registry supplies available output names and the first enabled default. The stored descriptor dispatches execution by trigger type. See [runtime configuration](usage.md#configuration) and [build profiles](build.md).
