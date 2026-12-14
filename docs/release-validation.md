# MicroAgent 0.2.0 release validation

## HTTP Pull resource protection

Run these checks against the release build. Use controlled clients and verify that incomplete or rejected requests trigger no collection.

- On IPv4 and IPv6, send incomplete requests and stop writing. Verify that the five-second inactivity timeout releases the slots.
- Repeat with clients that keep sending partial request lines or headers. Confirm that eight clients can hold all slots beyond five seconds, that a new scraper cannot obtain an HTTP response while the slots are held, and that scrapes recover after a slot is released.
- Repeat saturation on the explicit `dual` listener using both IPv4 and IPv6 clients. Verify that both families share the eight-connection limit.
- Verify that sequential keep-alive and pipelined scrapes succeed. Repeat the incomplete-request case on a reused connection after successful scrapes.
- Send an oversized header. Verify rejection with no collection and subsequent service to valid clients.
- Stall a response reader until server writes stop progressing. Verify inactivity cleanup, recovery after disconnect, and correct responses for other clients.
- Check descriptor counts before, during, and after repeated saturation and recovery. Confirm that admitted connections stay within the configured limit and that descriptors return to baseline.
- Send SIGINT and SIGTERM in separate runs while all slots are occupied. Verify prompt exit and closure of the listener and accepted connections.

## Untrusted-network deployment examples

For each documented example, validate the deployed gateway configuration with a slowly sent partial first request and a partial request on a reused connection. Verify that the gateway ends both at the configured absolute request-header deadline despite continued byte progress, and that normal scrapes succeed. Verify from the untrusted network that clients cannot reach MicroAgent directly over any enabled address family.

## Packaging and publication checklist

- Confirm the final Push and Pull release profiles and their architecture coverage. Check each release build's version and enabled modules against its manifest.
- Record final archive names, image tags and digests, and checksums from the packaged artifacts.
- Record the actual versions and license notices for distributed dependencies. Verify that the Pull-disabled artifacts have no libmicrohttpd dependency.
- Run the full release regression on the packaged profiles. Distinguish QEMU smoke tests from native tests.
- Record stripped and unstripped size, dependency closure, and matched runtime measurements using the [benchmark provenance guide](benchmarks.md). Publish measured results with their profile and environment.
- Record gateway validation results before publishing any untrusted-network deployment example.
- Update the public download and install instructions after the release artifacts are available.
