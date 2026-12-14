# MicroAgent Execution Efficiency

Date: 2026-12-14T11:21:26Z

## Comparison overview

All values are medians of valid trials. Hardware event and syscall counts are per completed collection. See detailed summaries for minimum and maximum.

### Hardware counters

| Binary | Output | Valid trials | Collections | Instructions | Cycles | Cache misses | Branches | Branch misses | IPC | Branch miss rate (%) | Cache MPKI |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| microagent-stdout | STDOUT | 5/5 | 62.000 | 79771.323 | 90932.484 | 2885.645 | 17333.065 | 737.548 | 0.877 | 4.255 | 35.748 |
| microagent-http-push | HTTP Push | 5/5 | 61.000 | 84833.852 | 113454.262 | 3801.557 | 18436.885 | 874.705 | 0.748 | 4.742 | 44.812 |
| microagent-http-pull | HTTP Pull | 5/5 | 59.000 | 183388.305 | 218323.271 | 5188.017 | 38187.254 | 1977.356 | 0.842 | 5.161 | 28.290 |
| microagent-stdout-http-push | STDOUT | 5/5 | 62.000 | 79873.532 | 90573.274 | 3017.306 | 17352.129 | 732.016 | 0.882 | 4.219 | 37.577 |
| microagent-stdout-http-push | HTTP Push | 5/5 | 61.000 | 84753.525 | 118130.410 | 3985.164 | 18410.738 | 933.377 | 0.724 | 4.924 | 46.587 |
| microagent-stdout-http-pull | STDOUT | 5/5 | 62.000 | 166115.871 | 164850.065 | 3311.145 | 34173.081 | 1347.565 | 1.008 | 3.940 | 19.934 |
| microagent-stdout-http-pull | HTTP Pull | 5/5 | 59.000 | 183251.339 | 228171.576 | 5376.115 | 38157.271 | 2041.271 | 0.806 | 5.332 | 29.841 |
| microagent-http-push-http-pull | HTTP Push | 5/5 | 61.000 | 172636.639 | 179244.049 | 4100.607 | 35549.443 | 1496.262 | 0.971 | 4.146 | 23.760 |
| microagent-http-push-http-pull | HTTP Pull | 5/5 | 60.000 | 181696.067 | 238517.852 | 5585.180 | 37845.050 | 2043.400 | 0.756 | 5.420 | 30.977 |
| microagent-full | STDOUT | 5/5 | 62.000 | 166199.565 | 168968.000 | 3336.968 | 34187.194 | 1351.742 | 0.985 | 3.954 | 20.078 |
| microagent-full | HTTP Push | 5/5 | 62.000 | 169812.581 | 187066.145 | 4050.468 | 34966.323 | 1526.613 | 0.908 | 4.365 | 23.853 |
| microagent-full | HTTP Pull | 5/5 | 60.000 | 181786.050 | 246750.623 | 5363.770 | 37864.200 | 2028.983 | 0.731 | 5.383 | 29.733 |
| microagent-stdout-static | STDOUT | 5/5 | 62.000 | 149770.984 | 132118.661 | 1684.613 | 35064.161 | 2073.613 | 1.134 | 5.918 | 11.255 |
| microagent-http-push-static | HTTP Push | 5/5 | 62.000 | 156982.355 | 165277.355 | 2495.705 | 36879.581 | 2278.065 | 0.949 | 6.173 | 15.823 |
| microagent-http-pull-static | HTTP Pull | 5/5 | 59.000 | 170117.034 | 212576.153 | 3886.797 | 39718.814 | 2769.610 | 0.800 | 6.977 | 22.848 |
| microagent-stdout-http-push-static | STDOUT | 5/5 | 62.000 | 149759.726 | 138687.855 | 1853.032 | 35044.016 | 2114.661 | 1.080 | 6.034 | 12.373 |
| microagent-stdout-http-push-static | HTTP Push | 5/5 | 61.000 | 158278.230 | 157108.738 | 2544.459 | 37104.836 | 2292.885 | 1.007 | 6.267 | 16.076 |
| microagent-stdout-http-pull-static | STDOUT | 5/5 | 62.000 | 150925.000 | 142250.387 | 1843.774 | 35386.952 | 2088.387 | 1.060 | 5.906 | 12.216 |
| microagent-stdout-http-pull-static | HTTP Pull | 5/5 | 59.000 | 170888.593 | 231601.400 | 4014.542 | 39928.746 | 2770.550 | 0.738 | 6.940 | 23.492 |
| microagent-http-push-http-pull-static | HTTP Push | 5/5 | 61.000 | 158323.033 | 165013.258 | 2713.869 | 37129.475 | 2303.082 | 0.943 | 6.231 | 17.166 |
| microagent-http-push-http-pull-static | HTTP Pull | 5/5 | 59.000 | 170118.068 | 210955.746 | 4062.983 | 39728.831 | 2716.542 | 0.806 | 6.842 | 23.883 |
| microagent-full-static | STDOUT | 5/5 | 62.000 | 149806.855 | 134204.952 | 1946.903 | 35063.419 | 2089.468 | 1.116 | 5.955 | 12.988 |
| microagent-full-static | HTTP Push | 5/5 | 61.000 | 158337.410 | 157279.000 | 2776.180 | 37129.492 | 2320.689 | 1.007 | 6.250 | 17.521 |
| microagent-full-static | HTTP Pull | 5/5 | 59.000 | 170143.864 | 217341.322 | 4100.153 | 39733.729 | 2742.729 | 0.783 | 6.907 | 24.098 |

### System calls

| Binary | Output | Valid trials | Collections | Syscalls |
| --- | --- | ---: | ---: | ---: |
| microagent-stdout | STDOUT | 3/3 | 61.000 | 32.262 |
| microagent-http-push | HTTP Push | 3/3 | 61.000 | 46.262 |
| microagent-http-pull | HTTP Pull | 3/3 | 59.000 | 46.729 |
| microagent-stdout-http-push | STDOUT | 3/3 | 61.000 | 32.262 |
| microagent-stdout-http-push | HTTP Push | 3/3 | 61.000 | 46.262 |
| microagent-stdout-http-pull | STDOUT | 3/3 | 61.000 | 34.361 |
| microagent-stdout-http-pull | HTTP Pull | 3/3 | 59.000 | 46.729 |
| microagent-http-push-http-pull | HTTP Push | 3/3 | 61.000 | 48.361 |
| microagent-http-push-http-pull | HTTP Pull | 3/3 | 59.000 | 46.729 |
| microagent-full | STDOUT | 3/3 | 61.000 | 34.361 |
| microagent-full | HTTP Push | 3/3 | 61.000 | 48.361 |
| microagent-full | HTTP Pull | 3/3 | 59.000 | 46.729 |
| microagent-stdout-static | STDOUT | 3/3 | 61.000 | 32.098 |
| microagent-http-push-static | HTTP Push | 3/3 | 61.000 | 46.098 |
| microagent-http-pull-static | HTTP Pull | 3/3 | 59.000 | 50.424 |
| microagent-stdout-http-push-static | STDOUT | 3/3 | 61.000 | 32.098 |
| microagent-stdout-http-push-static | HTTP Push | 3/3 | 61.000 | 46.098 |
| microagent-stdout-http-pull-static | STDOUT | 3/3 | 61.000 | 32.098 |
| microagent-stdout-http-pull-static | HTTP Pull | 3/3 | 59.000 | 50.424 |
| microagent-http-push-http-pull-static | HTTP Push | 3/3 | 61.000 | 46.098 |
| microagent-http-push-http-pull-static | HTTP Pull | 3/3 | 59.000 | 50.424 |
| microagent-full-static | STDOUT | 3/3 | 61.000 | 32.098 |
| microagent-full-static | HTTP Push | 3/3 | 61.000 | 46.098 |
| microagent-full-static | HTTP Pull | 3/3 | 59.000 | 50.424 |

## Measurement environment

```text
Linux Archlinux 7.3.6-arch1-2 #1 SMP PREEMPT_DYNAMIC Sat, 28 Nov 2026 21:15:57 +0000 x86_64 GNU/Linux
Architecture:                            x86_64
CPU(s):                                  8
Model name:                              Intel(R) Core(TM) i7-8550U CPU @ 1.80GHz
```

## 1. Static footprint

### Dynamic binaries

| Binary | Bytes | Text | Data | BSS |
| --- | ---: | ---: | ---: | ---: |
| microagent-stdout | 50544 | 29606 | 2908 | 352 |
| microagent-http-push | 60200 | 36781 | 3268 | 1328 |
| microagent-http-pull | 55560 | 34395 | 3176 | 360 |
| microagent-stdout-http-push | 60520 | 37836 | 3352 | 1328 |
| microagent-stdout-http-pull | 60040 | 35578 | 3300 | 360 |
| microagent-http-push-http-pull | 65424 | 42412 | 3604 | 1328 |
| microagent-full | 65744 | 43430 | 3688 | 1328 |

### Static binaries

| Binary | Bytes | Text | Data | BSS |
| --- | ---: | ---: | ---: | ---: |
| microagent-stdout-static | 71976 | 60523 | 3064 | 3072 |
| microagent-http-push-static | 100648 | 87418 | 3256 | 4032 |
| microagent-http-pull-static | 215352 | 200559 | 5240 | 3384 |
| microagent-stdout-http-push-static | 100648 | 88322 | 3320 | 4032 |
| microagent-stdout-http-pull-static | 215352 | 201463 | 5336 | 3384 |
| microagent-http-push-http-pull-static | 239928 | 226011 | 5528 | 4344 |
| microagent-full-static | 239928 | 226827 | 5592 | 4344 |

### Binary details

#### microagent-stdout

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=d6808c02cc1c8e89c7dd69df019266092d9ae93e, for GNU/Linux 4.4.0, not stripped

SHA-256:
dc27fcf6808f42aed1c0d80e369f8ab39737f920d800d156ce533a3bf5bab2b2  /opt/CProg/microagent/benchmarks/bin/microagent-stdout

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1152    1008
.dynstr                490    2160
.gnu.version            96    2650
.gnu.version_r          96    2752
.rela.dyn             3336    2848
.rela.plt              960    6184
.init                   27    8192
.plt                   656    8224
.text                16504    8880
.fini                   13   25384
.rodata               2744   28672
.eh_frame_hdr          428   31416
.eh_frame             2792   31848
.sframe                112   34640
.note.gnu.property      64   34784
.note.ABI-tag           32   34848
.init_array              8   38512
.fini_array              8   38520
.data.rel.ro          1864   38528
.dynamic               480   40392
.got                    40   40872
.got.plt               344   40936
.data                  164   41280
.bss                   352   41472
.comment                27       0
Total                32893



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-http-push

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=a94ce7a626658b1a7f5de87001dd884bf4178fec, for GNU/Linux 4.4.0, not stripped

SHA-256:
991ed631fda6bc52b2bc3cda4f41959b9257f9685e223df2ebd7a2b3308d025f  /opt/CProg/microagent/benchmarks/bin/microagent-http-push

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-push  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1560    1008
.dynstr                652    2568
.gnu.version           130    3220
.gnu.version_r          96    3352
.rela.dyn             3792    3448
.rela.plt             1368    7240
.init                   27   12288
.plt                   928   12320
.text                20955   13248
.fini                   13   34204
.rodata               3232   36864
.eh_frame_hdr          476   40096
.eh_frame             3240   40576
.sframe                112   43816
.note.gnu.property      64   43960
.note.ABI-tag           32   44024
.init_array              8   46480
.fini_array              8   46488
.data.rel.ro          2088   46496
.dynamic               480   48584
.got                    40   49064
.got.plt               480   49128
.data                  164   49632
.bss                  1328   49824
.comment                27       0
Total                41404



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-http-pull

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=d879ede79d7264f7de4e2544050a08ab3ecceb2d, for GNU/Linux 4.4.0, not stripped

SHA-256:
4bbcf76713218275aa29a0591d89e9c6143412f7d662bdb1189798b5ad960a87  /opt/CProg/microagent/benchmarks/bin/microagent-http-pull

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-pull  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1440    1008
.dynstr                779    2448
.gnu.version           120    3228
.gnu.version_r          96    3352
.rela.dyn             3600    3448
.rela.plt             1248    7048
.init                   27   12288
.plt                   848   12320
.text                19048   13168
.fini                   13   32216
.rodata               3272   32768
.eh_frame_hdr          460   36040
.eh_frame             3132   36504
.sframe                112   39640
.note.gnu.property      64   39784
.note.ABI-tag           32   39848
.init_array              8   42448
.fini_array              8   42456
.data.rel.ro          2024   42464
.dynamic               496   44488
.got                    40   44984
.got.plt               440   45032
.data                  160   45472
.bss                   360   45632
.comment                27       0
Total                37958



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libmicrohttpd.so.12]
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-stdout-http-push

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=838cae4cb93b5f3d1692b673e136b962897d2250, for GNU/Linux 4.4.0, not stripped

SHA-256:
c404ff9058df003dcc2f1c1564afd78bb42c73facb663751f8108a1b6791a852  /opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-push

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-push  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1608    1008
.dynstr                658    2616
.gnu.version           134    3274
.gnu.version_r          96    3408
.rela.dyn             3912    3504
.rela.plt             1416    7416
.init                   27   12288
.plt                   960   12320
.text                21512   13312
.fini                   13   34824
.rodata               3280   36864
.eh_frame_hdr          500   40144
.eh_frame             3408   40648
.sframe                112   44056
.note.gnu.property      64   44200
.note.ABI-tag           32   44264
.init_array              8   46416
.fini_array              8   46424
.data.rel.ro          2152   46432
.dynamic               480   48584
.got                    40   49064
.got.plt               496   49128
.data                  168   49632
.bss                  1328   49824
.comment                27       0
Total                42543



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-stdout-http-pull

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=2e1af09350ab5e177dde791519d1b04d320e01e3, for GNU/Linux 4.4.0, not stripped

SHA-256:
29a28ef7fead3ddcc8d957d91cbb7ddd78abd764eea7f38c132b9c00e2e5dbe1  /opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-pull

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-pull  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1512    1008
.dynstr                796    2520
.gnu.version           126    3316
.gnu.version_r          96    3448
.rela.dyn             3720    3544
.rela.plt             1320    7264
.init                   27   12288
.plt                   896   12320
.text                19656   13216
.fini                   13   32872
.rodata               3320   36864
.eh_frame_hdr          484   40184
.eh_frame             3300   40672
.sframe                112   43976
.note.gnu.property      64   44120
.note.ABI-tag           32   44184
.init_array              8   46448
.fini_array              8   46456
.data.rel.ro          2120   46464
.dynamic               496   48584
.got                    40   49080
.got.plt               464   49128
.data                  164   49600
.bss                   360   49792
.comment                27       0
Total                39265



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libmicrohttpd.so.12]
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-http-push-http-pull

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=6b5d4c55d5c5f8879ab52d2b57a7cc20e7449f8b, for GNU/Linux 4.4.0, not stripped

SHA-256:
d4118c3f6939038f0ae272b911f80e765756abeef9e0748fd747db6b433cd686  /opt/CProg/microagent/benchmarks/bin/microagent-http-push-http-pull

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-push-http-pull  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1848    1008
.dynstr                930    2856
.gnu.version           154    3786
.gnu.version_r          96    3944
.rela.dyn             4176    4040
.rela.plt             1656    8216
.init                   27   12288
.plt                  1120   12320
.text                24056   13440
.fini                   13   37496
.rodata               3744   40960
.eh_frame_hdr          532   44704
.eh_frame             3748   45240
.sframe                112   48992
.note.gnu.property      64   49136
.note.ABI-tag           32   49200
.init_array              8   54448
.fini_array              8   54456
.data.rel.ro          2312   54464
.dynamic               496   56776
.got                    40   57272
.got.plt               576   57320
.data                  164   57920
.bss                  1328   58112
.comment                27       0
Total                47371



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libmicrohttpd.so.12]
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-full

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=e386ed16cf3d45d8a3716ab593e0709516f82ce6, for GNU/Linux 4.4.0, not stripped

SHA-256:
84ab6ad02fb5c4b4a479124a696e0549a57e34ecd346aca3466a90ad3b7a4639  /opt/CProg/microagent/benchmarks/bin/microagent-full

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-full  :
section               size    addr
.note.gnu.build-id      36     904
.interp                 28     940
.gnu.hash               40     968
.dynsym               1896    1008
.dynstr                936    2904
.gnu.version           158    3840
.gnu.version_r          96    4000
.rela.dyn             4296    4096
.rela.plt             1704    8392
.init                   27   12288
.plt                  1152   12320
.text                24616   13504
.fini                   13   38120
.rodata               3776   40960
.eh_frame_hdr          556   44736
.eh_frame             3892   45296
.sframe                112   49192
.note.gnu.property      64   49336
.note.ABI-tag           32   49400
.init_array              8   54384
.fini_array              8   54392
.data.rel.ro          2376   54400
.dynamic               496   56776
.got                    40   57272
.got.plt               592   57320
.data                  168   57920
.bss                  1328   58112
.comment                27       0
Total                48473



Dynamic dependencies:
 0x0000000000000001 (NEEDED)             Shared library: [libmicrohttpd.so.12]
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
```

#### microagent-stdout-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=8232433790c36702851abc9908fe75815988bf04, stripped

SHA-256:
1d142ee58405a477c7fcee721a7677901af3e5d0a6c2b99b0b6734cc74b5aedb  /opt/CProg/microagent/benchmarks/bin/microagent-stdout-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout-static  :
section               size    addr
.note.gnu.property      48     680
.note.gnu.build-id      36     728
.gnu.hash               28     768
.dynsym                 24     800
.dynstr                  1     824
.rela.dyn             3576     832
.init                    3    8192
.text                46932    8256
.fini                    3   55188
.rodata               7000   57344
.eh_frame_hdr          412   64344
.eh_frame             2460   64760
.init_array              8   71344
.fini_array              8   71352
.data.rel.ro          1928   71360
.dynamic               368   73288
.got                    56   73656
.data                  696   73728
.bss                  3072   74432
.comment                28       0
Total                66687



Dynamic dependencies:
None
```

#### microagent-http-push-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=9eaf41be3f66ba25108087c8695180f9e62ae8b4, stripped

SHA-256:
269ac01ffcf0dc19bdfccfce77cbaa23ab4e75a2540d55b453bb17d48f421dfe  /opt/CProg/microagent/benchmarks/bin/microagent-http-push-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-push-static  :
section               size    addr
.note.gnu.property      48     680
.note.gnu.build-id      36     728
.gnu.hash               28     768
.dynsym                 24     800
.dynstr                  1     824
.rela.dyn             4032     832
.init                    3    8192
.text                71911    8256
.fini                    3   80167
.rodata               8108   81920
.eh_frame_hdr          452   90028
.eh_frame             2772   90480
.init_array              8   95728
.fini_array              8   95736
.data.rel.ro          2120   95744
.dynamic               368   97864
.got                    56   98232
.data                  696   98304
.bss                  4032   99008
.comment                28       0
Total                94734



Dynamic dependencies:
None
```

#### microagent-http-pull-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=b77d4985f9bfe34a014bc76e6e2944ce65fff00a, stripped

SHA-256:
990a6c651064b0718778ca6d733f28a3d3b7530ac27d4150b2366fec7948d99d  /opt/CProg/microagent/benchmarks/bin/microagent-http-pull-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-pull-static  :
section                size     addr
.note.gnu.property       48      680
.note.gnu.build-id       36      728
.gnu.hash                28      768
.dynsym                  24      800
.dynstr                   1      824
.rela.dyn              7104      832
.init                     3     8192
.text                148084     8256
.fini                     3   156340
.rodata               31600   159744
.eh_frame_hdr          1892   191344
.eh_frame             11736   193240
.init_array              16   212544
.fini_array              16   212560
.data.rel.ro           4072   212576
.dynamic                368   216648
.got                     56   217016
.data                   712   217088
.bss                   3384   217824
.comment                 28        0
Total                209211



Dynamic dependencies:
None
```

#### microagent-stdout-http-push-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=8316a4d3412faa5f93ee5cc7e1a86dc5ef720e07, stripped

SHA-256:
5a1d5d6dbd7712bd26ce3f51630f1d9bb828bd7143904f36e1b51c066d1aeb3d  /opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-push-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-push-static  :
section               size    addr
.note.gnu.property      48     680
.note.gnu.build-id      36     728
.gnu.hash               28     768
.dynsym                 24     800
.dynstr                  1     824
.rela.dyn             4152     832
.init                    3    8192
.text                72487    8256
.fini                    3   80743
.rodata               8140   81920
.eh_frame_hdr          476   90060
.eh_frame             2924   90536
.init_array              8   95664
.fini_array              8   95672
.data.rel.ro          2184   95680
.dynamic               368   97864
.got                    56   98232
.data                  696   98304
.bss                  4032   99008
.comment                28       0
Total                95702



Dynamic dependencies:
None
```

#### microagent-stdout-http-pull-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=9464ccb1dbb519b21cacc1493149d53897062f50, stripped

SHA-256:
ff2b6d69133a61782f7a238de2894ede7853cc0198e46db193f2f400e20cdcb9  /opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-pull-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-stdout-http-pull-static  :
section                size     addr
.note.gnu.property       48      680
.note.gnu.build-id       36      728
.gnu.hash                28      768
.dynsym                  24      800
.dynstr                   1      824
.rela.dyn              7224      832
.init                     3     8192
.text                148660     8256
.fini                     3   156916
.rodata               31632   159744
.eh_frame_hdr          1916   191376
.eh_frame             11888   193296
.init_array              16   212448
.fini_array              16   212464
.data.rel.ro           4168   212480
.dynamic                368   216648
.got                     56   217016
.data                   712   217088
.bss                   3384   217824
.comment                 28        0
Total                210211



Dynamic dependencies:
None
```

#### microagent-http-push-http-pull-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=d7118c734c4ff5eb87a3341c4ba5f89f0286a301, stripped

SHA-256:
836c74812916231b92b81a00a62b6a66d9800d2e79f5c3d81cf6d117089ac8b9  /opt/CProg/microagent/benchmarks/bin/microagent-http-push-http-pull-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-http-push-http-pull-static  :
section                size     addr
.note.gnu.property       48      680
.note.gnu.build-id       36      728
.gnu.hash                28      768
.dynsym                  24      800
.dynstr                   1      824
.rela.dyn              7680      832
.init                     3    12288
.text                171380    12352
.fini                     3   183732
.rodata               32652   184320
.eh_frame_hdr          1956   216972
.eh_frame             12200   218928
.init_array              16   236832
.fini_array              16   236848
.data.rel.ro           4360   236864
.dynamic                368   241224
.got                     56   241592
.data                   712   241664
.bss                   4344   242400
.comment                 28        0
Total                235911



Dynamic dependencies:
None
```

#### microagent-full-static

```text
MicroAgent 0.2.0

File information:
ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), static-pie linked, BuildID[sha1]=8e5171200e20df87038f69641e48cfb19e7f74cc, stripped

SHA-256:
377555f4e5d7e721ac557212153ea4e3ad193c294058536a60c2d59364ce515b  /opt/CProg/microagent/benchmarks/bin/microagent-full-static

ELF sections:
/opt/CProg/microagent/benchmarks/bin/microagent-full-static  :
section                size     addr
.note.gnu.property       48      680
.note.gnu.build-id       36      728
.gnu.hash                28      768
.dynsym                  24      800
.dynstr                   1      824
.rela.dyn              7800      832
.init                     3    12288
.text                171892    12352
.fini                     3   184244
.rodata               32684   184320
.eh_frame_hdr          1980   217004
.eh_frame             12328   218984
.init_array              16   236768
.fini_array              16   236784
.data.rel.ro           4424   236800
.dynamic                368   241224
.got                     56   241592
.data                   712   241664
.bss                   4344   242400
.comment                 28        0
Total                236791



Dynamic dependencies:
None
```

## 2. Execution efficiency

#### microagent-stdout — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4947436 | 79797.355 |
| cycles:u | 6419982 | 103548.097 |
| cache-misses:u | 169229 | 2729.500 |
| branches:u | 1075643 | 17349.081 |
| branch-misses:u | 51676 | 833.484 |

IPC: 0.771

Branch miss rate: 4.80%

Cache MPKI: 34.205

Raw perf counters:

```text
# started on Mon Dec 14 12:21:26 2026

4947436;;instructions:u;29897281;100.00;;
6419982;;cycles:u;29897281;100.00;;
169229;;cache-misses:u;29897281;100.00;;
1075643;;branches:u;29897281;100.00;;
51676;;branch-misses:u;29897281;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4945822 | 79771.323 |
| cycles:u | 5456918 | 88014.806 |
| cache-misses:u | 169675 | 2736.694 |
| branches:u | 1074463 | 17330.048 |
| branch-misses:u | 45241 | 729.694 |

IPC: 0.906

Branch miss rate: 4.21%

Cache MPKI: 34.307

Raw perf counters:

```text
# started on Mon Dec 14 12:22:27 2026

4945822;;instructions:u;28089169;100.00;;
5456918;;cycles:u;28089169;100.00;;
169675;;cache-misses:u;28089169;100.00;;
1074463;;branches:u;28089169;100.00;;
45241;;branch-misses:u;28089169;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4940615 | 79687.339 |
| cycles:u | 6217363 | 100280.048 |
| cache-misses:u | 178910 | 2885.645 |
| branches:u | 1073782 | 17319.065 |
| branch-misses:u | 50817 | 819.629 |

IPC: 0.795

Branch miss rate: 4.73%

Cache MPKI: 36.212

Raw perf counters:

```text
# started on Mon Dec 14 12:23:28 2026

4940615;;instructions:u;30546630;100.00;;
6217363;;cycles:u;30546630;100.00;;
178910;;cache-misses:u;30546630;100.00;;
1073782;;branches:u;30546630;100.00;;
50817;;branch-misses:u;30546630;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4944521 | 79750.339 |
| cycles:u | 5637814 | 90932.484 |
| cache-misses:u | 190186 | 3067.516 |
| branches:u | 1074650 | 17333.065 |
| branch-misses:u | 45728 | 737.548 |

IPC: 0.877

Branch miss rate: 4.26%

Cache MPKI: 38.464

Raw perf counters:

```text
# started on Mon Dec 14 12:24:29 2026

4944521;;instructions:u;30210431;100.00;;
5637814;;cycles:u;30210431;100.00;;
190186;;cache-misses:u;30210431;100.00;;
1074650;;branches:u;30210431;100.00;;
45728;;branch-misses:u;30210431;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5131262 | 82762.290 |
| cycles:u | 5607861 | 90449.371 |
| cache-misses:u | 183433 | 2958.597 |
| branches:u | 1116373 | 18006.016 |
| branch-misses:u | 45646 | 736.226 |

IPC: 0.915

Branch miss rate: 4.09%

Cache MPKI: 35.748

Raw perf counters:

```text
# started on Mon Dec 14 12:25:30 2026

5131262;;instructions:u;29993037;100.00;;
5607861;;cycles:u;29993037;100.00;;
183433;;cache-misses:u;29993037;100.00;;
1116373;;branches:u;29993037;100.00;;
45646;;branch-misses:u;29993037;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 4.089 | 4.255 | 4.804 |
| Cache MPKI | 34.205 | 35.748 | 38.464 |
| IPC | 0.771 | 0.877 | 0.915 |
| branch-misses:u | 729.694 | 737.548 | 833.484 |
| branches:u | 17319.065 | 17333.065 | 18006.016 |
| cache-misses:u | 2729.500 | 2885.645 | 3067.516 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 88014.806 | 90932.484 | 103548.097 |
| instructions:u | 79687.339 | 79771.323 | 82762.290 |

#### microagent-http-push — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5177405 | 84875.492 |
| cycles:u | 6911068 | 113296.197 |
| cache-misses:u | 245043 | 4017.098 |
| branches:u | 1125203 | 18445.951 |
| branch-misses:u | 53357 | 874.705 |

IPC: 0.749

Branch miss rate: 4.74%

Cache MPKI: 47.329

Raw perf counters:

```text
# started on Mon Dec 14 12:26:32 2026

5177405;;instructions:u;57278564;100.00;;
6911068;;cycles:u;57278564;100.00;;
245043;;cache-misses:u;57278564;100.00;;
1125203;;branches:u;57278564;100.00;;
53357;;branch-misses:u;57278564;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5174865 | 84833.852 |
| cycles:u | 6920710 | 113454.262 |
| cache-misses:u | 242150 | 3969.672 |
| branches:u | 1124650 | 18436.885 |
| branch-misses:u | 53099 | 870.475 |

IPC: 0.748

Branch miss rate: 4.72%

Cache MPKI: 46.793

Raw perf counters:

```text
# started on Mon Dec 14 12:27:33 2026

5174865;;instructions:u;55350757;100.00;;
6920710;;cycles:u;55350757;100.00;;
242150;;cache-misses:u;55350757;100.00;;
1124650;;branches:u;55350757;100.00;;
53099;;branch-misses:u;55350757;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5174890 | 84834.262 |
| cycles:u | 7278541 | 119320.344 |
| cache-misses:u | 231895 | 3801.557 |
| branches:u | 1124655 | 18436.967 |
| branch-misses:u | 54628 | 895.541 |

IPC: 0.711

Branch miss rate: 4.86%

Cache MPKI: 44.812

Raw perf counters:

```text
# started on Mon Dec 14 12:28:35 2026

5174890;;instructions:u;56924188;100.00;;
7278541;;cycles:u;56924188;100.00;;
231895;;cache-misses:u;56924188;100.00;;
1124655;;branches:u;56924188;100.00;;
54628;;branch-misses:u;56924188;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5173499 | 83443.532 |
| cycles:u | 6916779 | 111560.952 |
| cache-misses:u | 223384 | 3602.968 |
| branches:u | 1124462 | 18136.484 |
| branch-misses:u | 53155 | 857.339 |

IPC: 0.748

Branch miss rate: 4.73%

Cache MPKI: 43.179

Raw perf counters:

```text
# started on Mon Dec 14 12:29:36 2026

5173499;;instructions:u;56194005;100.00;;
6916779;;cycles:u;56194005;100.00;;
223384;;cache-misses:u;56194005;100.00;;
1124462;;branches:u;56194005;100.00;;
53155;;branch-misses:u;56194005;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5170586 | 84763.705 |
| cycles:u | 7504293 | 123021.197 |
| cache-misses:u | 229688 | 3765.377 |
| branches:u | 1123471 | 18417.557 |
| branch-misses:u | 62013 | 1016.607 |

IPC: 0.689

Branch miss rate: 5.52%

Cache MPKI: 44.422

Raw perf counters:

```text
# started on Mon Dec 14 12:30:37 2026

5170586;;instructions:u;58282376;100.00;;
7504293;;cycles:u;58282376;100.00;;
229688;;cache-misses:u;58282376;100.00;;
1123471;;branches:u;58282376;100.00;;
62013;;branch-misses:u;58282376;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 4.721 | 4.742 | 5.520 |
| Cache MPKI | 43.179 | 44.812 | 47.329 |
| IPC | 0.689 | 0.748 | 0.749 |
| branch-misses:u | 857.339 | 874.705 | 1016.607 |
| branches:u | 18136.484 | 18436.885 | 18445.951 |
| cache-misses:u | 3602.968 | 3801.557 | 4017.098 |
| collections | 61.000 | 61.000 | 62.000 |
| cycles:u | 111560.952 | 113454.262 | 123021.197 |
| instructions:u | 83443.532 | 84833.852 | 84875.492 |

#### microagent-http-pull — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10812243 | 183258.356 |
| cycles:u | 12886996 | 218423.661 |
| cache-misses:u | 307707 | 5215.373 |
| branches:u | 2251131 | 38154.763 |
| branch-misses:u | 114282 | 1936.983 |

IPC: 0.839

Branch miss rate: 5.08%

Cache MPKI: 28.459

Raw perf counters:

```text
# started on Mon Dec 14 12:31:38 2026

10812243;;instructions:u;52810206;100.00;;
12886996;;cycles:u;52810206;100.00;;
307707;;cache-misses:u;52810206;100.00;;
2251131;;branches:u;52810206;100.00;;
114282;;branch-misses:u;52810206;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10812315 | 183259.576 |
| cycles:u | 12834648 | 217536.407 |
| cache-misses:u | 307246 | 5207.559 |
| branches:u | 2251145 | 38155.000 |
| branch-misses:u | 118576 | 2009.763 |

IPC: 0.842

Branch miss rate: 5.27%

Cache MPKI: 28.416

Raw perf counters:

```text
# started on Mon Dec 14 12:32:40 2026

10812315;;instructions:u;53258850;100.00;;
12834648;;cycles:u;53258850;100.00;;
307246;;cache-misses:u;53258850;100.00;;
2251145;;branches:u;53258850;100.00;;
118576;;branch-misses:u;53258850;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10819976 | 183389.424 |
| cycles:u | 12644479 | 214313.203 |
| cache-misses:u | 305772 | 5182.576 |
| branches:u | 2253069 | 38187.610 |
| branch-misses:u | 115593 | 1959.203 |

IPC: 0.856

Branch miss rate: 5.13%

Cache MPKI: 28.260

Raw perf counters:

```text
# started on Mon Dec 14 12:33:41 2026

10819976;;instructions:u;54272250;100.00;;
12644479;;cycles:u;54272250;100.00;;
305772;;cache-misses:u;54272250;100.00;;
2253069;;branches:u;54272250;100.00;;
115593;;branch-misses:u;54272250;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10819910 | 183388.305 |
| cycles:u | 13001015 | 220356.186 |
| cache-misses:u | 306093 | 5188.017 |
| branches:u | 2253048 | 38187.254 |
| branch-misses:u | 116833 | 1980.220 |

IPC: 0.832

Branch miss rate: 5.19%

Cache MPKI: 28.290

Raw perf counters:

```text
# started on Mon Dec 14 12:34:43 2026

10819910;;instructions:u;54760178;100.00;;
13001015;;cycles:u;54760178;100.00;;
306093;;cache-misses:u;54760178;100.00;;
2253048;;branches:u;54760178;100.00;;
116833;;branch-misses:u;54760178;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10853897 | 183964.356 |
| cycles:u | 12881073 | 218323.271 |
| cache-misses:u | 300331 | 5090.356 |
| branches:u | 2260594 | 38315.153 |
| branch-misses:u | 116664 | 1977.356 |

IPC: 0.843

Branch miss rate: 5.16%

Cache MPKI: 27.670

Raw perf counters:

```text
# started on Mon Dec 14 12:35:44 2026

10853897;;instructions:u;54773135;100.00;;
12881073;;cycles:u;54773135;100.00;;
300331;;cache-misses:u;54773135;100.00;;
2260594;;branches:u;54773135;100.00;;
116664;;branch-misses:u;54773135;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.077 | 5.161 | 5.267 |
| Cache MPKI | 27.670 | 28.290 | 28.459 |
| IPC | 0.832 | 0.842 | 0.856 |
| branch-misses:u | 1936.983 | 1977.356 | 2009.763 |
| branches:u | 38154.763 | 38187.254 | 38315.153 |
| cache-misses:u | 5090.356 | 5188.017 | 5215.373 |
| collections | 59.000 | 59.000 | 59.000 |
| cycles:u | 214313.203 | 218323.271 | 220356.186 |
| instructions:u | 183258.356 | 183388.305 | 183964.356 |

#### microagent-stdout-http-push — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4950856 | 79852.516 |
| cycles:u | 5615543 | 90573.274 |
| cache-misses:u | 187073 | 3017.306 |
| branches:u | 1075832 | 17352.129 |
| branch-misses:u | 45385 | 732.016 |

IPC: 0.882

Branch miss rate: 4.22%

Cache MPKI: 37.786

Raw perf counters:

```text
# started on Mon Dec 14 12:36:46 2026

4950856;;instructions:u;30729517;100.00;;
5615543;;cycles:u;30729517;100.00;;
187073;;cache-misses:u;30729517;100.00;;
1075832;;branches:u;30729517;100.00;;
45385;;branch-misses:u;30729517;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4946957 | 79789.629 |
| cycles:u | 7096978 | 114467.387 |
| cache-misses:u | 176095 | 2840.242 |
| branches:u | 1074971 | 17338.242 |
| branch-misses:u | 56348 | 908.839 |

IPC: 0.697

Branch miss rate: 5.24%

Cache MPKI: 35.597

Raw perf counters:

```text
# started on Mon Dec 14 12:37:47 2026

4946957;;instructions:u;29398373;100.00;;
7096978;;cycles:u;29398373;100.00;;
176095;;cache-misses:u;29398373;100.00;;
1074971;;branches:u;29398373;100.00;;
56348;;branch-misses:u;29398373;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4952159 | 79873.532 |
| cycles:u | 6046881 | 97530.339 |
| cache-misses:u | 174390 | 2812.742 |
| branches:u | 1075647 | 17349.145 |
| branch-misses:u | 47946 | 773.323 |

IPC: 0.819

Branch miss rate: 4.46%

Cache MPKI: 35.215

Raw perf counters:

```text
# started on Mon Dec 14 12:38:48 2026

4952159;;instructions:u;32222273;100.00;;
6046881;;cycles:u;32222273;100.00;;
174390;;cache-misses:u;32222273;100.00;;
1075647;;branches:u;32222273;100.00;;
47946;;branch-misses:u;32222273;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 4993017 | 80532.532 |
| cycles:u | 5485110 | 88469.516 |
| cache-misses:u | 187625 | 3026.210 |
| branches:u | 1085319 | 17505.145 |
| branch-misses:u | 43760 | 705.806 |

IPC: 0.910

Branch miss rate: 4.03%

Cache MPKI: 37.577

Raw perf counters:

```text
# started on Mon Dec 14 12:39:49 2026

4993017;;instructions:u;28724782;100.00;;
5485110;;cycles:u;28724782;100.00;;
187625;;cache-misses:u;28724782;100.00;;
1085319;;branches:u;28724782;100.00;;
43760;;branch-misses:u;28724782;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5002562 | 80686.484 |
| cycles:u | 5454116 | 87969.613 |
| cache-misses:u | 200976 | 3241.548 |
| branches:u | 1087548 | 17541.097 |
| branch-misses:u | 43157 | 696.081 |

IPC: 0.917

Branch miss rate: 3.97%

Cache MPKI: 40.175

Raw perf counters:

```text
# started on Mon Dec 14 12:40:50 2026

5002562;;instructions:u;29850794;100.00;;
5454116;;cycles:u;29850794;100.00;;
200976;;cache-misses:u;29850794;100.00;;
1087548;;branches:u;29850794;100.00;;
43157;;branch-misses:u;29850794;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 3.968 | 4.219 | 5.242 |
| Cache MPKI | 35.215 | 37.577 | 40.175 |
| IPC | 0.697 | 0.882 | 0.917 |
| branch-misses:u | 696.081 | 732.016 | 908.839 |
| branches:u | 17338.242 | 17352.129 | 17541.097 |
| cache-misses:u | 2812.742 | 3017.306 | 3241.548 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 87969.613 | 90573.274 | 114467.387 |
| instructions:u | 79789.629 | 79873.532 | 80686.484 |

#### microagent-stdout-http-push — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5218057 | 85541.918 |
| cycles:u | 7205955 | 118130.410 |
| cache-misses:u | 243095 | 3985.164 |
| branches:u | 1133657 | 18584.541 |
| branch-misses:u | 56936 | 933.377 |

IPC: 0.724

Branch miss rate: 5.02%

Cache MPKI: 46.587

Raw perf counters:

```text
# started on Mon Dec 14 12:41:52 2026

5218057;;instructions:u;55958204;100.00;;
7205955;;cycles:u;55958204;100.00;;
243095;;cache-misses:u;55958204;100.00;;
1133657;;branches:u;55958204;100.00;;
56936;;branch-misses:u;55958204;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5168043 | 84722.016 |
| cycles:u | 7111472 | 116581.508 |
| cache-misses:u | 257926 | 4228.295 |
| branches:u | 1122745 | 18405.656 |
| branch-misses:u | 53920 | 883.934 |

IPC: 0.727

Branch miss rate: 4.80%

Cache MPKI: 49.908

Raw perf counters:

```text
# started on Mon Dec 14 12:42:53 2026

5168043;;instructions:u;57345311;100.00;;
7111472;;cycles:u;57345311;100.00;;
257926;;cache-misses:u;57345311;100.00;;
1122745;;branches:u;57345311;100.00;;
53920;;branch-misses:u;57345311;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5516113 | 90428.082 |
| cycles:u | 7464920 | 122375.738 |
| cache-misses:u | 237320 | 3890.492 |
| branches:u | 1197519 | 19631.459 |
| branch-misses:u | 57537 | 943.230 |

IPC: 0.739

Branch miss rate: 4.80%

Cache MPKI: 43.023

Raw perf counters:

```text
# started on Mon Dec 14 12:43:54 2026

5516113;;instructions:u;58826313;100.00;;
7464920;;cycles:u;58826313;100.00;;
237320;;cache-misses:u;58826313;100.00;;
1197519;;branches:u;58826313;100.00;;
57537;;branch-misses:u;58826313;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5169965 | 84753.525 |
| cycles:u | 7598886 | 124571.902 |
| cache-misses:u | 255162 | 4182.984 |
| branches:u | 1123055 | 18410.738 |
| branch-misses:u | 57596 | 944.197 |

IPC: 0.680

Branch miss rate: 5.13%

Cache MPKI: 49.355

Raw perf counters:

```text
# started on Mon Dec 14 12:44:56 2026

5169965;;instructions:u;54578542;100.00;;
7598886;;cycles:u;54578542;100.00;;
255162;;cache-misses:u;54578542;100.00;;
1123055;;branches:u;54578542;100.00;;
57596;;branch-misses:u;54578542;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 5168043 | 84722.016 |
| cycles:u | 7203556 | 118091.082 |
| cache-misses:u | 234134 | 3838.262 |
| branches:u | 1122745 | 18405.656 |
| branch-misses:u | 55279 | 906.213 |

IPC: 0.717

Branch miss rate: 4.92%

Cache MPKI: 45.304

Raw perf counters:

```text
# started on Mon Dec 14 12:45:57 2026

5168043;;instructions:u;53859760;100.00;;
7203556;;cycles:u;53859760;100.00;;
234134;;cache-misses:u;53859760;100.00;;
1122745;;branches:u;53859760;100.00;;
55279;;branch-misses:u;53859760;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 4.803 | 4.924 | 5.129 |
| Cache MPKI | 43.023 | 46.587 | 49.908 |
| IPC | 0.680 | 0.724 | 0.739 |
| branch-misses:u | 883.934 | 933.377 | 944.197 |
| branches:u | 18405.656 | 18410.738 | 19631.459 |
| cache-misses:u | 3838.262 | 3985.164 | 4228.295 |
| collections | 61.000 | 61.000 | 61.000 |
| cycles:u | 116581.508 | 118130.410 | 124571.902 |
| instructions:u | 84722.016 | 84753.525 | 90428.082 |

#### microagent-stdout-http-pull — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10306132 | 166227.935 |
| cycles:u | 11003606 | 177477.516 |
| cache-misses:u | 238084 | 3840.065 |
| branches:u | 2120480 | 34201.290 |
| branch-misses:u | 83549 | 1347.565 |

IPC: 0.937

Branch miss rate: 3.94%

Cache MPKI: 23.101

Raw perf counters:

```text
# started on Mon Dec 14 12:46:58 2026

10306132;;instructions:u;33760014;100.00;;
11003606;;cycles:u;33760014;100.00;;
238084;;cache-misses:u;33760014;100.00;;
2120480;;branches:u;33760014;100.00;;
83549;;branch-misses:u;33760014;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10298653 | 166107.306 |
| cycles:u | 10220704 | 164850.065 |
| cache-misses:u | 205291 | 3311.145 |
| branches:u | 2118618 | 34171.258 |
| branch-misses:u | 92216 | 1487.355 |

IPC: 1.008

Branch miss rate: 4.35%

Cache MPKI: 19.934

Raw perf counters:

```text
# started on Mon Dec 14 12:47:59 2026

10298653;;instructions:u;29569618;100.00;;
10220704;;cycles:u;29569618;100.00;;
205291;;cache-misses:u;29569618;100.00;;
2118618;;branches:u;29569618;100.00;;
92216;;branch-misses:u;29569618;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10299184 | 166115.871 |
| cycles:u | 9127967 | 147225.274 |
| cache-misses:u | 211205 | 3406.532 |
| branches:u | 2118731 | 34173.081 |
| branch-misses:u | 78247 | 1262.048 |

IPC: 1.128

Branch miss rate: 3.69%

Cache MPKI: 20.507

Raw perf counters:

```text
# started on Mon Dec 14 12:49:00 2026

10299184;;instructions:u;31694799;100.00;;
9127967;;cycles:u;31694799;100.00;;
211205;;cache-misses:u;31694799;100.00;;
2118731;;branches:u;31694799;100.00;;
78247;;branch-misses:u;31694799;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10300793 | 166141.823 |
| cycles:u | 9499879 | 153223.855 |
| cache-misses:u | 199022 | 3210.032 |
| branches:u | 2119304 | 34182.323 |
| branch-misses:u | 81455 | 1313.790 |

IPC: 1.084

Branch miss rate: 3.84%

Cache MPKI: 19.321

Raw perf counters:

```text
# started on Mon Dec 14 12:50:02 2026

10300793;;instructions:u;25083385;100.00;;
9499879;;cycles:u;25083385;100.00;;
199022;;cache-misses:u;25083385;100.00;;
2119304;;branches:u;25083385;100.00;;
81455;;branch-misses:u;25083385;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10297844 | 166094.258 |
| cycles:u | 10716528 | 172847.226 |
| cache-misses:u | 182974 | 2951.194 |
| branches:u | 2118393 | 34167.629 |
| branch-misses:u | 94947 | 1531.403 |

IPC: 0.961

Branch miss rate: 4.48%

Cache MPKI: 17.768

Raw perf counters:

```text
# started on Mon Dec 14 12:51:03 2026

10297844;;instructions:u;13814518;100.00;;
10716528;;cycles:u;13814518;100.00;;
182974;;cache-misses:u;13814518;100.00;;
2118393;;branches:u;13814518;100.00;;
94947;;branch-misses:u;13814518;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 3.693 | 3.940 | 4.482 |
| Cache MPKI | 17.768 | 19.934 | 23.101 |
| IPC | 0.937 | 1.008 | 1.128 |
| branch-misses:u | 1262.048 | 1347.565 | 1531.403 |
| branches:u | 34167.629 | 34173.081 | 34201.290 |
| cache-misses:u | 2951.194 | 3311.145 | 3840.065 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 147225.274 | 164850.065 | 177477.516 |
| instructions:u | 166094.258 | 166115.871 | 166227.935 |

#### microagent-stdout-http-pull — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10988286 | 180135.836 |
| cycles:u | 14372297 | 235611.426 |
| cache-misses:u | 327943 | 5376.115 |
| branches:u | 2290159 | 37543.590 |
| branch-misses:u | 124880 | 2047.213 |

IPC: 0.765

Branch miss rate: 5.45%

Cache MPKI: 29.845

Raw perf counters:

```text
# started on Mon Dec 14 12:52:04 2026

10988286;;instructions:u;20944496;100.00;;
14372297;;cycles:u;20944496;100.00;;
327943;;cache-misses:u;20944496;100.00;;
2290159;;branches:u;20944496;100.00;;
124880;;branch-misses:u;20944496;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10935872 | 182264.533 |
| cycles:u | 14413172 | 240219.533 |
| cache-misses:u | 336984 | 5616.400 |
| branches:u | 2278570 | 37976.167 |
| branch-misses:u | 125501 | 2091.683 |

IPC: 0.759

Branch miss rate: 5.51%

Cache MPKI: 30.815

Raw perf counters:

```text
# started on Mon Dec 14 12:53:06 2026

10935872;;instructions:u;31573699;100.00;;
14413172;;cycles:u;31573699;100.00;;
336984;;cache-misses:u;31573699;100.00;;
2278570;;branches:u;31573699;100.00;;
125501;;branch-misses:u;31573699;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10846569 | 183840.153 |
| cycles:u | 13462123 | 228171.576 |
| cache-misses:u | 323674 | 5486.000 |
| branches:u | 2258803 | 38284.797 |
| branch-misses:u | 120435 | 2041.271 |

IPC: 0.806

Branch miss rate: 5.33%

Cache MPKI: 29.841

Raw perf counters:

```text
# started on Mon Dec 14 12:54:07 2026

10846569;;instructions:u;46728574;100.00;;
13462123;;cycles:u;46728574;100.00;;
323674;;cache-misses:u;46728574;100.00;;
2258803;;branches:u;46728574;100.00;;
120435;;branch-misses:u;46728574;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10811829 | 183251.339 |
| cycles:u | 12890564 | 218484.136 |
| cache-misses:u | 305252 | 5173.763 |
| branches:u | 2251279 | 38157.271 |
| branch-misses:u | 114076 | 1933.492 |

IPC: 0.839

Branch miss rate: 5.07%

Cache MPKI: 28.233

Raw perf counters:

```text
# started on Mon Dec 14 12:55:09 2026

10811829;;instructions:u;54039258;100.00;;
12890564;;cycles:u;54039258;100.00;;
305252;;cache-misses:u;54039258;100.00;;
2251279;;branches:u;54039258;100.00;;
114076;;branch-misses:u;54039258;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10845921 | 183829.169 |
| cycles:u | 12891578 | 218501.322 |
| cache-misses:u | 307695 | 5215.169 |
| branches:u | 2258619 | 38281.678 |
| branch-misses:u | 118436 | 2007.390 |

IPC: 0.841

Branch miss rate: 5.24%

Cache MPKI: 28.370

Raw perf counters:

```text
# started on Mon Dec 14 12:56:10 2026

10845921;;instructions:u;52752910;100.00;;
12891578;;cycles:u;52752910;100.00;;
307695;;cache-misses:u;52752910;100.00;;
2258619;;branches:u;52752910;100.00;;
118436;;branch-misses:u;52752910;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.067 | 5.332 | 5.508 |
| Cache MPKI | 28.233 | 29.841 | 30.815 |
| IPC | 0.759 | 0.806 | 0.841 |
| branch-misses:u | 1933.492 | 2041.271 | 2091.683 |
| branches:u | 37543.590 | 38157.271 | 38284.797 |
| cache-misses:u | 5173.763 | 5376.115 | 5616.400 |
| collections | 59.000 | 59.000 | 61.000 |
| cycles:u | 218484.136 | 228171.576 | 240219.533 |
| instructions:u | 180135.836 | 183251.339 | 183840.153 |

#### microagent-http-push-http-pull — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10708753 | 175553.328 |
| cycles:u | 10933887 | 179244.049 |
| cache-misses:u | 249401 | 4088.541 |
| branches:u | 2208450 | 36204.098 |
| branch-misses:u | 91272 | 1496.262 |

IPC: 0.979

Branch miss rate: 4.13%

Cache MPKI: 23.289

Raw perf counters:

```text
# started on Mon Dec 14 12:57:12 2026

10708753;;instructions:u;56196526;100.00;;
10933887;;cycles:u;56196526;100.00;;
249401;;cache-misses:u;56196526;100.00;;
2208450;;branches:u;56196526;100.00;;
91272;;branch-misses:u;56196526;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10530835 | 172636.639 |
| cycles:u | 10804908 | 177129.639 |
| cache-misses:u | 268589 | 4403.098 |
| branches:u | 2168516 | 35549.443 |
| branch-misses:u | 88053 | 1443.492 |

IPC: 0.975

Branch miss rate: 4.06%

Cache MPKI: 25.505

Raw perf counters:

```text
# started on Mon Dec 14 12:58:13 2026

10530835;;instructions:u;63956843;100.00;;
10804908;;cycles:u;63956843;100.00;;
268589;;cache-misses:u;63956843;100.00;;
2168516;;branches:u;63956843;100.00;;
88053;;branch-misses:u;63956843;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10534344 | 172694.164 |
| cycles:u | 10849734 | 177864.492 |
| cache-misses:u | 265316 | 4349.443 |
| branches:u | 2169558 | 35566.525 |
| branch-misses:u | 89949 | 1474.574 |

IPC: 0.971

Branch miss rate: 4.15%

Cache MPKI: 25.186

Raw perf counters:

```text
# started on Mon Dec 14 12:59:14 2026

10534344;;instructions:u;61454732;100.00;;
10849734;;cycles:u;61454732;100.00;;
265316;;cache-misses:u;61454732;100.00;;
2169558;;branches:u;61454732;100.00;;
89949;;branch-misses:u;61454732;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10530863 | 169852.629 |
| cycles:u | 11788268 | 190133.355 |
| cache-misses:u | 243869 | 3933.371 |
| branches:u | 2168522 | 34976.161 |
| branch-misses:u | 100064 | 1613.935 |

IPC: 0.893

Branch miss rate: 4.61%

Cache MPKI: 23.158

Raw perf counters:

```text
# started on Mon Dec 14 13:00:16 2026

10530863;;instructions:u;59432876;100.00;;
11788268;;cycles:u;59432876;100.00;;
243869;;cache-misses:u;59432876;100.00;;
2168522;;branches:u;59432876;100.00;;
100064;;branch-misses:u;59432876;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10527659 | 172584.574 |
| cycles:u | 11493948 | 188425.377 |
| cache-misses:u | 250137 | 4100.607 |
| branches:u | 2167816 | 35537.967 |
| branch-misses:u | 94186 | 1544.033 |

IPC: 0.916

Branch miss rate: 4.34%

Cache MPKI: 23.760

Raw perf counters:

```text
# started on Mon Dec 14 13:01:17 2026

10527659;;instructions:u;31956953;100.00;;
11493948;;cycles:u;31956953;100.00;;
250137;;cache-misses:u;31956953;100.00;;
2167816;;branches:u;31956953;100.00;;
94186;;branch-misses:u;31956953;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 4.061 | 4.146 | 4.614 |
| Cache MPKI | 23.158 | 23.760 | 25.505 |
| IPC | 0.893 | 0.971 | 0.979 |
| branch-misses:u | 1443.492 | 1496.262 | 1613.935 |
| branches:u | 34976.161 | 35549.443 | 36204.098 |
| cache-misses:u | 3933.371 | 4100.607 | 4403.098 |
| collections | 61.000 | 61.000 | 62.000 |
| cycles:u | 177129.639 | 179244.049 | 190133.355 |
| instructions:u | 169852.629 | 172636.639 | 175553.328 |

#### microagent-http-push-http-pull — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10812401 | 183261.034 |
| cycles:u | 14209508 | 240839.119 |
| cache-misses:u | 319249 | 5411.000 |
| branches:u | 2250918 | 38151.153 |
| branch-misses:u | 123456 | 2092.475 |

IPC: 0.761

Branch miss rate: 5.48%

Cache MPKI: 29.526

Raw perf counters:

```text
# started on Mon Dec 14 13:02:18 2026

10812401;;instructions:u;44920996;100.00;;
14209508;;cycles:u;44920996;100.00;;
319249;;cache-misses:u;44920996;100.00;;
2250918;;branches:u;44920996;100.00;;
123456;;branch-misses:u;44920996;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10901764 | 181696.067 |
| cycles:u | 14881162 | 248019.367 |
| cache-misses:u | 339250 | 5654.167 |
| branches:u | 2270703 | 37845.050 |
| branch-misses:u | 131392 | 2189.867 |

IPC: 0.733

Branch miss rate: 5.79%

Cache MPKI: 31.119

Raw perf counters:

```text
# started on Mon Dec 14 13:03:19 2026

10901764;;instructions:u;22899364;100.00;;
14881162;;cycles:u;22899364;100.00;;
339250;;cache-misses:u;22899364;100.00;;
2270703;;branches:u;22899364;100.00;;
131392;;branch-misses:u;22899364;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10999071 | 180312.639 |
| cycles:u | 14549589 | 238517.852 |
| cache-misses:u | 348744 | 5717.115 |
| branches:u | 2292507 | 37582.082 |
| branch-misses:u | 124264 | 2037.115 |

IPC: 0.756

Branch miss rate: 5.42%

Cache MPKI: 31.707

Raw perf counters:

```text
# started on Mon Dec 14 13:04:20 2026

10999071;;instructions:u;21962837;100.00;;
14549589;;cycles:u;21962837;100.00;;
348744;;cache-misses:u;21962837;100.00;;
2292507;;branches:u;21962837;100.00;;
124264;;branch-misses:u;21962837;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10912371 | 181872.850 |
| cycles:u | 14259012 | 237650.200 |
| cache-misses:u | 334545 | 5575.750 |
| branches:u | 2273516 | 37891.933 |
| branch-misses:u | 122604 | 2043.400 |

IPC: 0.765

Branch miss rate: 5.39%

Cache MPKI: 30.657

Raw perf counters:

```text
# started on Mon Dec 14 13:05:23 2026

10912371;;instructions:u;22238734;100.00;;
14259012;;cycles:u;22238734;100.00;;
334545;;cache-misses:u;22238734;100.00;;
2273516;;branches:u;22238734;100.00;;
122604;;branch-misses:u;22238734;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10998302 | 180300.033 |
| cycles:u | 14542878 | 238407.836 |
| cache-misses:u | 340696 | 5585.180 |
| branches:u | 2291783 | 37570.213 |
| branch-misses:u | 123801 | 2029.525 |

IPC: 0.756

Branch miss rate: 5.40%

Cache MPKI: 30.977

Raw perf counters:

```text
# started on Mon Dec 14 13:06:25 2026

10998302;;instructions:u;21322909;100.00;;
14542878;;cycles:u;21322909;100.00;;
340696;;cache-misses:u;21322909;100.00;;
2291783;;branches:u;21322909;100.00;;
123801;;branch-misses:u;21322909;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.393 | 5.420 | 5.786 |
| Cache MPKI | 29.526 | 30.977 | 31.707 |
| IPC | 0.733 | 0.756 | 0.765 |
| branch-misses:u | 2029.525 | 2043.400 | 2189.867 |
| branches:u | 37570.213 | 37845.050 | 38151.153 |
| cache-misses:u | 5411.000 | 5585.180 | 5717.115 |
| collections | 59.000 | 60.000 | 61.000 |
| cycles:u | 237650.200 | 238517.852 | 248019.367 |
| instructions:u | 180300.033 | 181696.067 | 183261.034 |

#### microagent-full — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10304319 | 166198.694 |
| cycles:u | 10011544 | 161476.516 |
| cache-misses:u | 207028 | 3339.161 |
| branches:u | 2119606 | 34187.194 |
| branch-misses:u | 80845 | 1303.952 |

IPC: 1.029

Branch miss rate: 3.81%

Cache MPKI: 20.091

Raw perf counters:

```text
# started on Mon Dec 14 13:07:27 2026

10304319;;instructions:u;13158855;100.00;;
10011544;;cycles:u;13158855;100.00;;
207028;;cache-misses:u;13158855;100.00;;
2119606;;branches:u;13158855;100.00;;
80845;;branch-misses:u;13158855;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10304546 | 166202.355 |
| cycles:u | 10640992 | 171628.903 |
| cache-misses:u | 207570 | 3347.903 |
| branches:u | 2119672 | 34188.258 |
| branch-misses:u | 83808 | 1351.742 |

IPC: 0.968

Branch miss rate: 3.95%

Cache MPKI: 20.144

Raw perf counters:

```text
# started on Mon Dec 14 13:08:28 2026

10304546;;instructions:u;14161837;100.00;;
10640992;;cycles:u;14161837;100.00;;
207570;;cache-misses:u;14161837;100.00;;
2119672;;branches:u;14161837;100.00;;
83808;;branch-misses:u;14161837;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10304224 | 166197.161 |
| cycles:u | 10918236 | 176100.581 |
| cache-misses:u | 206892 | 3336.968 |
| branches:u | 2119583 | 34186.823 |
| branch-misses:u | 93568 | 1509.161 |

IPC: 0.944

Branch miss rate: 4.41%

Cache MPKI: 20.078

Raw perf counters:

```text
# started on Mon Dec 14 13:09:29 2026

10304224;;instructions:u;20359783;100.00;;
10918236;;cycles:u;20359783;100.00;;
206892;;cache-misses:u;20359783;100.00;;
2119583;;branches:u;20359783;100.00;;
93568;;branch-misses:u;20359783;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10316537 | 166395.758 |
| cycles:u | 10476016 | 168968.000 |
| cache-misses:u | 206864 | 3336.516 |
| branches:u | 2122533 | 34234.403 |
| branch-misses:u | 83971 | 1354.371 |

IPC: 0.985

Branch miss rate: 3.96%

Cache MPKI: 20.052

Raw perf counters:

```text
# started on Mon Dec 14 13:10:30 2026

10316537;;instructions:u;23944919;100.00;;
10476016;;cycles:u;23944919;100.00;;
206864;;cache-misses:u;23944919;100.00;;
2122533;;branches:u;23944919;100.00;;
83971;;branch-misses:u;23944919;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10304373 | 166199.565 |
| cycles:u | 9215907 | 148643.661 |
| cache-misses:u | 196508 | 3169.484 |
| branches:u | 2119595 | 34187.016 |
| branch-misses:u | 79674 | 1285.065 |

IPC: 1.118

Branch miss rate: 3.76%

Cache MPKI: 19.070

Raw perf counters:

```text
# started on Mon Dec 14 13:11:31 2026

10304373;;instructions:u;29029275;100.00;;
9215907;;cycles:u;29029275;100.00;;
196508;;cache-misses:u;29029275;100.00;;
2119595;;branches:u;29029275;100.00;;
79674;;branch-misses:u;29029275;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 3.759 | 3.954 | 4.414 |
| Cache MPKI | 19.070 | 20.078 | 20.144 |
| IPC | 0.944 | 0.985 | 1.118 |
| branch-misses:u | 1285.065 | 1351.742 | 1509.161 |
| branches:u | 34186.823 | 34187.194 | 34234.403 |
| cache-misses:u | 3169.484 | 3336.968 | 3347.903 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 148643.661 | 168968.000 | 176100.581 |
| instructions:u | 166197.161 | 166199.565 | 166395.758 |

#### microagent-full — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10527340 | 169795.806 |
| cycles:u | 11656965 | 188015.565 |
| cache-misses:u | 241427 | 3893.984 |
| branches:u | 2167659 | 34962.242 |
| branch-misses:u | 95190 | 1535.323 |

IPC: 0.903

Branch miss rate: 4.39%

Cache MPKI: 22.933

Raw perf counters:

```text
# started on Mon Dec 14 13:12:33 2026

10527340;;instructions:u;48904517;100.00;;
11656965;;cycles:u;48904517;100.00;;
241427;;cache-misses:u;48904517;100.00;;
2167659;;branches:u;48904517;100.00;;
95190;;branch-misses:u;48904517;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10528380 | 169812.581 |
| cycles:u | 11280944 | 181950.710 |
| cache-misses:u | 251129 | 4050.468 |
| branches:u | 2167912 | 34966.323 |
| branch-misses:u | 93214 | 1503.452 |

IPC: 0.933

Branch miss rate: 4.30%

Cache MPKI: 23.853

Raw perf counters:

```text
# started on Mon Dec 14 13:13:34 2026

10528380;;instructions:u;47735635;100.00;;
11280944;;cycles:u;47735635;100.00;;
251129;;cache-misses:u;47735635;100.00;;
2167912;;branches:u;47735635;100.00;;
93214;;branch-misses:u;47735635;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10536084 | 172722.689 |
| cycles:u | 12319534 | 201959.574 |
| cache-misses:u | 268508 | 4401.770 |
| branches:u | 2169875 | 35571.721 |
| branch-misses:u | 97921 | 1605.262 |

IPC: 0.855

Branch miss rate: 4.51%

Cache MPKI: 25.485

Raw perf counters:

```text
# started on Mon Dec 14 13:14:35 2026

10536084;;instructions:u;57395733;100.00;;
12319534;;cycles:u;57395733;100.00;;
268508;;cache-misses:u;57395733;100.00;;
2169875;;branches:u;57395733;100.00;;
97921;;branch-misses:u;57395733;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10528162 | 169809.065 |
| cycles:u | 11245517 | 181379.306 |
| cache-misses:u | 250718 | 4043.839 |
| branches:u | 2167859 | 34965.468 |
| branch-misses:u | 90832 | 1465.032 |

IPC: 0.936

Branch miss rate: 4.19%

Cache MPKI: 23.814

Raw perf counters:

```text
# started on Mon Dec 14 13:15:37 2026

10528162;;instructions:u;33699727;100.00;;
11245517;;cycles:u;33699727;100.00;;
250718;;cache-misses:u;33699727;100.00;;
2167859;;branches:u;33699727;100.00;;
90832;;branch-misses:u;33699727;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10530801 | 169851.629 |
| cycles:u | 11598101 | 187066.145 |
| cache-misses:u | 256381 | 4135.177 |
| branches:u | 2168302 | 34972.613 |
| branch-misses:u | 94650 | 1526.613 |

IPC: 0.908

Branch miss rate: 4.37%

Cache MPKI: 24.346

Raw perf counters:

```text
# started on Mon Dec 14 13:16:38 2026

10530801;;instructions:u;56289231;100.00;;
11598101;;cycles:u;56289231;100.00;;
256381;;cache-misses:u;56289231;100.00;;
2168302;;branches:u;56289231;100.00;;
94650;;branch-misses:u;56289231;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 4.190 | 4.365 | 4.513 |
| Cache MPKI | 22.933 | 23.853 | 25.485 |
| IPC | 0.855 | 0.908 | 0.936 |
| branch-misses:u | 1465.032 | 1526.613 | 1605.262 |
| branches:u | 34962.242 | 34966.323 | 35571.721 |
| cache-misses:u | 3893.984 | 4050.468 | 4401.770 |
| collections | 61.000 | 62.000 | 62.000 |
| cycles:u | 181379.306 | 187066.145 | 201959.574 |
| instructions:u | 169795.806 | 169812.581 | 172722.689 |

#### microagent-full — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10957059 | 182617.650 |
| cycles:u | 13892615 | 231543.583 |
| cache-misses:u | 319898 | 5331.633 |
| branches:u | 2283157 | 38052.617 |
| branch-misses:u | 121739 | 2028.983 |

IPC: 0.789

Branch miss rate: 5.33%

Cache MPKI: 29.196

Raw perf counters:

```text
# started on Mon Dec 14 13:17:39 2026

10957059;;instructions:u;23325186;100.00;;
13892615;;cycles:u;23325186;100.00;;
319898;;cache-misses:u;23325186;100.00;;
2283157;;branches:u;23325186;100.00;;
121739;;branch-misses:u;23325186;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10999963 | 180327.262 |
| cycles:u | 15051788 | 246750.623 |
| cache-misses:u | 333634 | 5469.410 |
| branches:u | 2292650 | 37584.426 |
| branch-misses:u | 123404 | 2023.016 |

IPC: 0.731

Branch miss rate: 5.38%

Cache MPKI: 30.330

Raw perf counters:

```text
# started on Mon Dec 14 13:18:40 2026

10999963;;instructions:u;19950250;100.00;;
15051788;;cycles:u;19950250;100.00;;
333634;;cache-misses:u;19950250;100.00;;
2292650;;branches:u;19950250;100.00;;
123404;;branch-misses:u;19950250;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 11004424 | 180400.393 |
| cycles:u | 15166668 | 248633.902 |
| cache-misses:u | 327190 | 5363.770 |
| branches:u | 2293678 | 37601.279 |
| branch-misses:u | 128032 | 2098.885 |

IPC: 0.726

Branch miss rate: 5.58%

Cache MPKI: 29.733

Raw perf counters:

```text
# started on Mon Dec 14 13:19:42 2026

11004424;;instructions:u;19771304;100.00;;
15166668;;cycles:u;19771304;100.00;;
327190;;cache-misses:u;19771304;100.00;;
2293678;;branches:u;19771304;100.00;;
128032;;branch-misses:u;19771304;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10907163 | 181786.050 |
| cycles:u | 16142272 | 269037.867 |
| cache-misses:u | 332581 | 5543.017 |
| branches:u | 2271852 | 37864.200 |
| branch-misses:u | 126105 | 2101.750 |

IPC: 0.676

Branch miss rate: 5.55%

Cache MPKI: 30.492

Raw perf counters:

```text
# started on Mon Dec 14 13:20:44 2026

10907163;;instructions:u;37234985;100.00;;
16142272;;cycles:u;37234985;100.00;;
332581;;cache-misses:u;37234985;100.00;;
2271852;;branches:u;37234985;100.00;;
126105;;branch-misses:u;37234985;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10858881 | 184048.831 |
| cycles:u | 12820523 | 217297.000 |
| cache-misses:u | 310724 | 5266.508 |
| branches:u | 2261150 | 38324.576 |
| branch-misses:u | 115868 | 1963.864 |

IPC: 0.847

Branch miss rate: 5.12%

Cache MPKI: 28.615

Raw perf counters:

```text
# started on Mon Dec 14 13:21:46 2026

10858881;;instructions:u;50989580;100.00;;
12820523;;cycles:u;50989580;100.00;;
310724;;cache-misses:u;50989580;100.00;;
2261150;;branches:u;50989580;100.00;;
115868;;branch-misses:u;50989580;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.124 | 5.383 | 5.582 |
| Cache MPKI | 28.615 | 29.733 | 30.492 |
| IPC | 0.676 | 0.731 | 0.847 |
| branch-misses:u | 1963.864 | 2028.983 | 2101.750 |
| branches:u | 37584.426 | 37864.200 | 38324.576 |
| cache-misses:u | 5266.508 | 5363.770 | 5543.017 |
| collections | 59.000 | 60.000 | 61.000 |
| cycles:u | 217297.000 | 246750.623 | 269037.867 |
| instructions:u | 180327.262 | 181786.050 | 184048.831 |

#### microagent-stdout-static — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9291753 | 149866.984 |
| cycles:u | 8301054 | 133887.968 |
| cache-misses:u | 103765 | 1673.629 |
| branches:u | 2175590 | 35090.161 |
| branch-misses:u | 128907 | 2079.145 |

IPC: 1.119

Branch miss rate: 5.93%

Cache MPKI: 11.167

Raw perf counters:

```text
# started on Mon Dec 14 13:22:48 2026

9291753;;instructions:u;40723872;100.00;;
8301054;;cycles:u;40723872;100.00;;
103765;;cache-misses:u;40723872;100.00;;
2175590;;branches:u;40723872;100.00;;
128907;;branch-misses:u;40723872;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9285801 | 149770.984 |
| cycles:u | 8640712 | 139366.323 |
| cache-misses:u | 106216 | 1713.161 |
| branches:u | 2173978 | 35064.161 |
| branch-misses:u | 132732 | 2140.839 |

IPC: 1.075

Branch miss rate: 6.11%

Cache MPKI: 11.439

Raw perf counters:

```text
# started on Mon Dec 14 13:23:49 2026

9285801;;instructions:u;36350242;100.00;;
8640712;;cycles:u;36350242;100.00;;
106216;;cache-misses:u;36350242;100.00;;
2173978;;branches:u;36350242;100.00;;
132732;;branch-misses:u;36350242;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9285801 | 149770.984 |
| cycles:u | 8094426 | 130555.258 |
| cache-misses:u | 104211 | 1680.823 |
| branches:u | 2173978 | 35064.161 |
| branch-misses:u | 127823 | 2061.661 |

IPC: 1.147

Branch miss rate: 5.88%

Cache MPKI: 11.223

Raw perf counters:

```text
# started on Mon Dec 14 13:24:50 2026

9285801;;instructions:u;37793823;100.00;;
8094426;;cycles:u;37793823;100.00;;
104211;;cache-misses:u;37793823;100.00;;
2173978;;branches:u;37793823;100.00;;
127823;;branch-misses:u;37793823;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9279848 | 149674.968 |
| cycles:u | 8013861 | 129255.823 |
| cache-misses:u | 104446 | 1684.613 |
| branches:u | 2172365 | 35038.145 |
| branch-misses:u | 128564 | 2073.613 |

IPC: 1.158

Branch miss rate: 5.92%

Cache MPKI: 11.255

Raw perf counters:

```text
# started on Mon Dec 14 13:25:51 2026

9279848;;instructions:u;38865388;100.00;;
8013861;;cycles:u;38865388;100.00;;
104446;;cache-misses:u;38865388;100.00;;
2172365;;branches:u;38865388;100.00;;
128564;;branch-misses:u;38865388;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9285802 | 149771.000 |
| cycles:u | 8191357 | 132118.661 |
| cache-misses:u | 106963 | 1725.210 |
| branches:u | 2173979 | 35064.177 |
| branch-misses:u | 127790 | 2061.129 |

IPC: 1.134

Branch miss rate: 5.88%

Cache MPKI: 11.519

Raw perf counters:

```text
# started on Mon Dec 14 13:26:52 2026

9285802;;instructions:u;41208681;100.00;;
8191357;;cycles:u;41208681;100.00;;
106963;;cache-misses:u;41208681;100.00;;
2173979;;branches:u;41208681;100.00;;
127790;;branch-misses:u;41208681;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.878 | 5.918 | 6.105 |
| Cache MPKI | 11.167 | 11.255 | 11.519 |
| IPC | 1.075 | 1.134 | 1.158 |
| branch-misses:u | 2061.129 | 2073.613 | 2140.839 |
| branches:u | 35038.145 | 35064.161 | 35090.161 |
| cache-misses:u | 1673.629 | 1684.613 | 1725.210 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 129255.823 | 132118.661 | 139366.323 |
| instructions:u | 149674.968 | 149770.984 | 149866.984 |

#### microagent-http-push-static — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9725506 | 156863.000 |
| cycles:u | 10642529 | 171653.694 |
| cache-misses:u | 160571 | 2589.855 |
| branches:u | 2284533 | 36847.306 |
| branch-misses:u | 140221 | 2261.629 |

IPC: 0.914

Branch miss rate: 6.14%

Cache MPKI: 16.510

Raw perf counters:

```text
# started on Mon Dec 14 13:27:53 2026

9725506;;instructions:u;73907106;100.00;;
10642529;;cycles:u;73907106;100.00;;
160571;;cache-misses:u;73907106;100.00;;
2284533;;branches:u;73907106;100.00;;
140221;;branch-misses:u;73907106;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9734775 | 157012.500 |
| cycles:u | 9909137 | 159824.790 |
| cache-misses:u | 161698 | 2608.032 |
| branches:u | 2287845 | 36900.726 |
| branch-misses:u | 141240 | 2278.065 |

IPC: 0.982

Branch miss rate: 6.17%

Cache MPKI: 16.610

Raw perf counters:

```text
# started on Mon Dec 14 13:28:55 2026

9734775;;instructions:u;61971471;100.00;;
9909137;;cycles:u;61971471;100.00;;
161698;;cache-misses:u;61971471;100.00;;
2287845;;branches:u;61971471;100.00;;
141240;;branch-misses:u;61971471;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9726362 | 159448.557 |
| cycles:u | 10031873 | 164456.934 |
| cache-misses:u | 152238 | 2495.705 |
| branches:u | 2284459 | 37450.148 |
| branch-misses:u | 141567 | 2320.770 |

IPC: 0.970

Branch miss rate: 6.20%

Cache MPKI: 15.652

Raw perf counters:

```text
# started on Mon Dec 14 13:29:56 2026

9726362;;instructions:u;38451564;100.00;;
10031873;;cycles:u;38451564;100.00;;
152238;;cache-misses:u;38451564;100.00;;
2284459;;branches:u;38451564;100.00;;
141567;;branch-misses:u;38451564;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9721873 | 156804.403 |
| cycles:u | 10247196 | 165277.355 |
| cache-misses:u | 153833 | 2481.177 |
| branches:u | 2283251 | 36826.629 |
| branch-misses:u | 140555 | 2267.016 |

IPC: 0.949

Branch miss rate: 6.16%

Cache MPKI: 15.823

Raw perf counters:

```text
# started on Mon Dec 14 13:30:57 2026

9721873;;instructions:u;45679328;100.00;;
10247196;;cycles:u;45679328;100.00;;
153833;;cache-misses:u;45679328;100.00;;
2283251;;branches:u;45679328;100.00;;
140555;;branch-misses:u;45679328;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9732906 | 156982.355 |
| cycles:u | 10512709 | 169559.823 |
| cache-misses:u | 149173 | 2406.016 |
| branches:u | 2286534 | 36879.581 |
| branch-misses:u | 141404 | 2280.710 |

IPC: 0.926

Branch miss rate: 6.18%

Cache MPKI: 15.327

Raw perf counters:

```text
# started on Mon Dec 14 13:31:59 2026

9732906;;instructions:u;27901126;100.00;;
10512709;;cycles:u;27901126;100.00;;
149173;;cache-misses:u;27901126;100.00;;
2286534;;branches:u;27901126;100.00;;
141404;;branch-misses:u;27901126;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.138 | 6.173 | 6.197 |
| Cache MPKI | 15.327 | 15.823 | 16.610 |
| IPC | 0.914 | 0.949 | 0.982 |
| branch-misses:u | 2261.629 | 2278.065 | 2320.770 |
| branches:u | 36826.629 | 36879.581 | 37450.148 |
| cache-misses:u | 2406.016 | 2495.705 | 2608.032 |
| collections | 61.000 | 62.000 | 62.000 |
| cycles:u | 159824.790 | 165277.355 | 171653.694 |
| instructions:u | 156804.403 | 156982.355 | 159448.557 |

#### microagent-http-pull-static — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10205586 | 170093.100 |
| cycles:u | 13387501 | 223125.017 |
| cache-misses:u | 228573 | 3809.550 |
| branches:u | 2382792 | 39713.200 |
| branch-misses:u | 168242 | 2804.033 |

IPC: 0.762

Branch miss rate: 7.06%

Cache MPKI: 22.397

Raw perf counters:

```text
# started on Mon Dec 14 13:33:00 2026

10205586;;instructions:u;56811323;100.00;;
13387501;;cycles:u;56811323;100.00;;
228573;;cache-misses:u;56811323;100.00;;
2382792;;branches:u;56811323;100.00;;
168242;;branch-misses:u;56811323;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10031250 | 170021.186 |
| cycles:u | 12459747 | 211182.153 |
| cache-misses:u | 230110 | 3900.169 |
| branches:u | 2341885 | 39692.966 |
| branch-misses:u | 163407 | 2769.610 |

IPC: 0.805

Branch miss rate: 6.98%

Cache MPKI: 22.939

Raw perf counters:

```text
# started on Mon Dec 14 13:34:02 2026

10031250;;instructions:u;77791550;100.00;;
12459747;;cycles:u;77791550;100.00;;
230110;;cache-misses:u;77791550;100.00;;
2341885;;branches:u;77791550;100.00;;
163407;;branch-misses:u;77791550;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036905 | 170117.034 |
| cycles:u | 12531828 | 212403.864 |
| cache-misses:u | 229321 | 3886.797 |
| branches:u | 2343410 | 39718.814 |
| branch-misses:u | 162022 | 2746.136 |

IPC: 0.801

Branch miss rate: 6.91%

Cache MPKI: 22.848

Raw perf counters:

```text
# started on Mon Dec 14 13:35:04 2026

10036905;;instructions:u;76772600;100.00;;
12531828;;cycles:u;76772600;100.00;;
229321;;cache-misses:u;76772600;100.00;;
2343410;;branches:u;76772600;100.00;;
162022;;branch-misses:u;76772600;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036918 | 170117.254 |
| cycles:u | 12741364 | 215955.322 |
| cache-misses:u | 229805 | 3895.000 |
| branches:u | 2343413 | 39718.864 |
| branch-misses:u | 163502 | 2771.220 |

IPC: 0.788

Branch miss rate: 6.98%

Cache MPKI: 22.896

Raw perf counters:

```text
# started on Mon Dec 14 13:36:05 2026

10036918;;instructions:u;77183375;100.00;;
12741364;;cycles:u;77183375;100.00;;
229805;;cache-misses:u;77183375;100.00;;
2343413;;branches:u;77183375;100.00;;
163502;;branch-misses:u;77183375;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036911 | 170117.136 |
| cycles:u | 12541993 | 212576.153 |
| cache-misses:u | 226435 | 3837.881 |
| branches:u | 2343416 | 39718.915 |
| branch-misses:u | 162416 | 2752.814 |

IPC: 0.800

Branch miss rate: 6.93%

Cache MPKI: 22.560

Raw perf counters:

```text
# started on Mon Dec 14 13:37:07 2026

10036911;;instructions:u;76738980;100.00;;
12541993;;cycles:u;76738980;100.00;;
226435;;cache-misses:u;76738980;100.00;;
2343416;;branches:u;76738980;100.00;;
162416;;branch-misses:u;76738980;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.914 | 6.977 | 7.061 |
| Cache MPKI | 22.397 | 22.848 | 22.939 |
| IPC | 0.762 | 0.800 | 0.805 |
| branch-misses:u | 2746.136 | 2769.610 | 2804.033 |
| branches:u | 39692.966 | 39718.814 | 39718.915 |
| cache-misses:u | 3809.550 | 3886.797 | 3900.169 |
| collections | 59.000 | 59.000 | 60.000 |
| cycles:u | 211182.153 | 212576.153 | 223125.017 |
| instructions:u | 170021.186 | 170117.034 | 170117.254 |

#### microagent-stdout-http-push-static — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9279154 | 149663.774 |
| cycles:u | 8672382 | 139877.129 |
| cache-misses:u | 118562 | 1912.290 |
| branches:u | 2171120 | 35018.065 |
| branch-misses:u | 130745 | 2108.790 |

IPC: 1.070

Branch miss rate: 6.02%

Cache MPKI: 12.777

Raw perf counters:

```text
# started on Mon Dec 14 13:38:08 2026

9279154;;instructions:u;41917700;100.00;;
8672382;;cycles:u;41917700;100.00;;
118562;;cache-misses:u;41917700;100.00;;
2171120;;branches:u;41917700;100.00;;
130745;;branch-misses:u;41917700;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9291058 | 149855.774 |
| cycles:u | 8366450 | 134942.742 |
| cache-misses:u | 118884 | 1917.484 |
| branches:u | 2174344 | 35070.065 |
| branch-misses:u | 128650 | 2075.000 |

IPC: 1.111

Branch miss rate: 5.92%

Cache MPKI: 12.796

Raw perf counters:

```text
# started on Mon Dec 14 13:39:09 2026

9291058;;instructions:u;41602105;100.00;;
8366450;;cycles:u;41602105;100.00;;
118884;;cache-misses:u;41602105;100.00;;
2174344;;branches:u;41602105;100.00;;
128650;;branch-misses:u;41602105;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9285107 | 149759.790 |
| cycles:u | 8598647 | 138687.855 |
| cache-misses:u | 114888 | 1853.032 |
| branches:u | 2172733 | 35044.081 |
| branch-misses:u | 132152 | 2131.484 |

IPC: 1.080

Branch miss rate: 6.08%

Cache MPKI: 12.373

Raw perf counters:

```text
# started on Mon Dec 14 13:40:11 2026

9285107;;instructions:u;40034529;100.00;;
8598647;;cycles:u;40034529;100.00;;
114888;;cache-misses:u;40034529;100.00;;
2172733;;branches:u;40034529;100.00;;
132152;;branch-misses:u;40034529;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9285103 | 149759.726 |
| cycles:u | 8433509 | 136024.339 |
| cache-misses:u | 114298 | 1843.516 |
| branches:u | 2172729 | 35044.016 |
| branch-misses:u | 131109 | 2114.661 |

IPC: 1.101

Branch miss rate: 6.03%

Cache MPKI: 12.310

Raw perf counters:

```text
# started on Mon Dec 14 13:41:12 2026

9285103;;instructions:u;37592594;100.00;;
8433509;;cycles:u;37592594;100.00;;
114298;;cache-misses:u;37592594;100.00;;
2172729;;branches:u;37592594;100.00;;
131109;;branch-misses:u;37592594;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9279151 | 149663.726 |
| cycles:u | 8802852 | 141981.484 |
| cache-misses:u | 111985 | 1806.210 |
| branches:u | 2171117 | 35018.016 |
| branch-misses:u | 131936 | 2128.000 |

IPC: 1.054

Branch miss rate: 6.08%

Cache MPKI: 12.068

Raw perf counters:

```text
# started on Mon Dec 14 13:42:13 2026

9279151;;instructions:u;44701490;100.00;;
8802852;;cycles:u;44701490;100.00;;
111985;;cache-misses:u;44701490;100.00;;
2171117;;branches:u;44701490;100.00;;
131936;;branch-misses:u;44701490;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.917 | 6.034 | 6.082 |
| Cache MPKI | 12.068 | 12.373 | 12.796 |
| IPC | 1.054 | 1.080 | 1.111 |
| branch-misses:u | 2075.000 | 2114.661 | 2131.484 |
| branches:u | 35018.016 | 35044.016 | 35070.065 |
| cache-misses:u | 1806.210 | 1853.032 | 1917.484 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 134942.742 | 138687.855 | 141981.484 |
| instructions:u | 149663.726 | 149759.726 | 149855.774 |

#### microagent-stdout-http-push-static — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9654972 | 158278.230 |
| cycles:u | 9301165 | 152478.115 |
| cache-misses:u | 155081 | 2542.311 |
| branches:u | 2263393 | 37104.803 |
| branch-misses:u | 138984 | 2278.426 |

IPC: 1.038

Branch miss rate: 6.14%

Cache MPKI: 16.062

Raw perf counters:

```text
# started on Mon Dec 14 13:43:14 2026

9654972;;instructions:u;70393985;100.00;;
9301165;;cycles:u;70393985;100.00;;
155081;;cache-misses:u;70393985;100.00;;
2263393;;branches:u;70393985;100.00;;
138984;;branch-misses:u;70393985;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9654982 | 158278.393 |
| cycles:u | 9583633 | 157108.738 |
| cache-misses:u | 155212 | 2544.459 |
| branches:u | 2263403 | 37104.967 |
| branch-misses:u | 142004 | 2327.934 |

IPC: 1.007

Branch miss rate: 6.27%

Cache MPKI: 16.076

Raw perf counters:

```text
# started on Mon Dec 14 13:44:16 2026

9654982;;instructions:u;70222527;100.00;;
9583633;;cycles:u;70222527;100.00;;
155212;;cache-misses:u;70222527;100.00;;
2263403;;branches:u;70222527;100.00;;
142004;;branch-misses:u;70222527;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9654106 | 158264.033 |
| cycles:u | 9290661 | 152305.918 |
| cache-misses:u | 155688 | 2552.262 |
| branches:u | 2263457 | 37105.852 |
| branch-misses:u | 139866 | 2292.885 |

IPC: 1.039

Branch miss rate: 6.18%

Cache MPKI: 16.127

Raw perf counters:

```text
# started on Mon Dec 14 13:45:17 2026

9654106;;instructions:u;71509012;100.00;;
9290661;;cycles:u;71509012;100.00;;
155688;;cache-misses:u;71509012;100.00;;
2263457;;branches:u;71509012;100.00;;
139866;;branch-misses:u;71509012;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9656629 | 155752.081 |
| cycles:u | 9786021 | 157839.048 |
| cache-misses:u | 152718 | 2463.194 |
| branches:u | 2263847 | 36513.661 |
| branch-misses:u | 141880 | 2288.387 |

IPC: 0.987

Branch miss rate: 6.27%

Cache MPKI: 15.815

Raw perf counters:

```text
# started on Mon Dec 14 13:46:18 2026

9656629;;instructions:u;63511867;100.00;;
9786021;;cycles:u;63511867;100.00;;
152718;;cache-misses:u;63511867;100.00;;
2263847;;branches:u;63511867;100.00;;
141880;;branch-misses:u;63511867;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9654974 | 158278.262 |
| cycles:u | 10390702 | 170339.377 |
| cache-misses:u | 155504 | 2549.246 |
| branches:u | 2263395 | 37104.836 |
| branch-misses:u | 141935 | 2326.803 |

IPC: 0.929

Branch miss rate: 6.27%

Cache MPKI: 16.106

Raw perf counters:

```text
# started on Mon Dec 14 13:47:20 2026

9654974;;instructions:u;71170308;100.00;;
10390702;;cycles:u;71170308;100.00;;
155504;;cache-misses:u;71170308;100.00;;
2263395;;branches:u;71170308;100.00;;
141935;;branch-misses:u;71170308;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.141 | 6.267 | 6.274 |
| Cache MPKI | 15.815 | 16.076 | 16.127 |
| IPC | 0.929 | 1.007 | 1.039 |
| branch-misses:u | 2278.426 | 2292.885 | 2327.934 |
| branches:u | 36513.661 | 37104.836 | 37105.852 |
| cache-misses:u | 2463.194 | 2544.459 | 2552.262 |
| collections | 61.000 | 61.000 | 62.000 |
| cycles:u | 152305.918 | 157108.738 | 170339.377 |
| instructions:u | 155752.081 | 158278.230 | 158278.393 |

#### microagent-stdout-http-pull-static — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9357353 | 150925.048 |
| cycles:u | 8561871 | 138094.694 |
| cache-misses:u | 117182 | 1890.032 |
| branches:u | 2193994 | 35387.000 |
| branch-misses:u | 129474 | 2088.290 |

IPC: 1.093

Branch miss rate: 5.90%

Cache MPKI: 12.523

Raw perf counters:

```text
# started on Mon Dec 14 13:48:21 2026

9357353;;instructions:u;32044961;100.00;;
8561871;;cycles:u;32044961;100.00;;
117182;;cache-misses:u;32044961;100.00;;
2193994;;branches:u;32044961;100.00;;
129474;;branch-misses:u;32044961;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9357352 | 150925.032 |
| cycles:u | 8986675 | 144946.371 |
| cache-misses:u | 114314 | 1843.774 |
| branches:u | 2193993 | 35386.984 |
| branch-misses:u | 131372 | 2118.903 |

IPC: 1.041

Branch miss rate: 5.99%

Cache MPKI: 12.216

Raw perf counters:

```text
# started on Mon Dec 14 13:49:22 2026

9357352;;instructions:u;15826047;100.00;;
8986675;;cycles:u;15826047;100.00;;
114314;;cache-misses:u;15826047;100.00;;
2193993;;branches:u;15826047;100.00;;
131372;;branch-misses:u;15826047;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9351400 | 150829.032 |
| cycles:u | 8819524 | 142250.387 |
| cache-misses:u | 115306 | 1859.774 |
| branches:u | 2192381 | 35360.984 |
| branch-misses:u | 129480 | 2088.387 |

IPC: 1.060

Branch miss rate: 5.91%

Cache MPKI: 12.330

Raw perf counters:

```text
# started on Mon Dec 14 13:50:23 2026

9351400;;instructions:u;17370109;100.00;;
8819524;;cycles:u;17370109;100.00;;
115306;;cache-misses:u;17370109;100.00;;
2192381;;branches:u;17370109;100.00;;
129480;;branch-misses:u;17370109;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9357350 | 150925.000 |
| cycles:u | 9003419 | 145216.435 |
| cache-misses:u | 114222 | 1842.290 |
| branches:u | 2193991 | 35386.952 |
| branch-misses:u | 130510 | 2105.000 |

IPC: 1.039

Branch miss rate: 5.95%

Cache MPKI: 12.207

Raw perf counters:

```text
# started on Mon Dec 14 13:51:24 2026

9357350;;instructions:u;14726657;100.00;;
9003419;;cycles:u;14726657;100.00;;
114222;;cache-misses:u;14726657;100.00;;
2193991;;branches:u;14726657;100.00;;
130510;;branch-misses:u;14726657;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9357347 | 150924.952 |
| cycles:u | 8678711 | 139979.210 |
| cache-misses:u | 111977 | 1806.081 |
| branches:u | 2193988 | 35386.903 |
| branch-misses:u | 128578 | 2073.839 |

IPC: 1.078

Branch miss rate: 5.86%

Cache MPKI: 11.967

Raw perf counters:

```text
# started on Mon Dec 14 13:52:25 2026

9357347;;instructions:u;13675220;100.00;;
8678711;;cycles:u;13675220;100.00;;
111977;;cache-misses:u;13675220;100.00;;
2193988;;branches:u;13675220;100.00;;
128578;;branch-misses:u;13675220;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.860 | 5.906 | 5.988 |
| Cache MPKI | 11.967 | 12.216 | 12.523 |
| IPC | 1.039 | 1.060 | 1.093 |
| branch-misses:u | 2073.839 | 2088.387 | 2118.903 |
| branches:u | 35360.984 | 35386.952 | 35387.000 |
| cache-misses:u | 1806.081 | 1843.774 | 1890.032 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 138094.694 | 142250.387 | 145216.435 |
| instructions:u | 150829.032 | 150925.000 | 150925.048 |

#### microagent-stdout-http-pull-static — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10257631 | 170960.517 |
| cycles:u | 13896084 | 231601.400 |
| cache-misses:u | 232507 | 3875.117 |
| branches:u | 2396934 | 39948.900 |
| branch-misses:u | 163851 | 2730.850 |

IPC: 0.738

Branch miss rate: 6.84%

Cache MPKI: 22.667

Raw perf counters:

```text
# started on Mon Dec 14 13:53:26 2026

10257631;;instructions:u;42794508;100.00;;
13896084;;cycles:u;42794508;100.00;;
232507;;cache-misses:u;42794508;100.00;;
2396934;;branches:u;42794508;100.00;;
163851;;branch-misses:u;42794508;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 60

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10251852 | 170864.200 |
| cycles:u | 13425907 | 223765.117 |
| cache-misses:u | 239930 | 3998.833 |
| branches:u | 2395365 | 39922.750 |
| branch-misses:u | 166233 | 2770.550 |

IPC: 0.764

Branch miss rate: 6.94%

Cache MPKI: 23.404

Raw perf counters:

```text
# started on Mon Dec 14 13:54:28 2026

10251852;;instructions:u;48772588;100.00;;
13425907;;cycles:u;48772588;100.00;;
239930;;cache-misses:u;48772588;100.00;;
2395365;;branches:u;48772588;100.00;;
166233;;branch-misses:u;48772588;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10082427 | 170888.593 |
| cycles:u | 14001645 | 237316.017 |
| cache-misses:u | 236858 | 4014.542 |
| branches:u | 2355796 | 39928.746 |
| branch-misses:u | 167404 | 2837.356 |

IPC: 0.720

Branch miss rate: 7.11%

Cache MPKI: 23.492

Raw perf counters:

```text
# started on Mon Dec 14 13:55:30 2026

10082427;;instructions:u;71960401;100.00;;
14001645;;cycles:u;71960401;100.00;;
236858;;cache-misses:u;71960401;100.00;;
2355796;;branches:u;71960401;100.00;;
167404;;branch-misses:u;71960401;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10093740 | 171080.339 |
| cycles:u | 13662202 | 231562.746 |
| cache-misses:u | 238923 | 4049.542 |
| branches:u | 2358859 | 39980.661 |
| branch-misses:u | 162939 | 2761.678 |

IPC: 0.739

Branch miss rate: 6.91%

Cache MPKI: 23.670

Raw perf counters:

```text
# started on Mon Dec 14 13:56:32 2026

10093740;;instructions:u;58492227;100.00;;
13662202;;cycles:u;58492227;100.00;;
238923;;cache-misses:u;58492227;100.00;;
2358859;;branches:u;58492227;100.00;;
162939;;branch-misses:u;58492227;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10082414 | 170888.373 |
| cycles:u | 13938716 | 236249.424 |
| cache-misses:u | 237651 | 4027.983 |
| branches:u | 2355793 | 39928.695 |
| branch-misses:u | 166915 | 2829.068 |

IPC: 0.723

Branch miss rate: 7.09%

Cache MPKI: 23.571

Raw perf counters:

```text
# started on Mon Dec 14 13:57:33 2026

10082414;;instructions:u;64864888;100.00;;
13938716;;cycles:u;64864888;100.00;;
237651;;cache-misses:u;64864888;100.00;;
2355793;;branches:u;64864888;100.00;;
166915;;branch-misses:u;64864888;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.836 | 6.940 | 7.106 |
| Cache MPKI | 22.667 | 23.492 | 23.670 |
| IPC | 0.720 | 0.738 | 0.764 |
| branch-misses:u | 2730.850 | 2770.550 | 2837.356 |
| branches:u | 39922.750 | 39928.746 | 39980.661 |
| cache-misses:u | 3875.117 | 4014.542 | 4049.542 |
| collections | 59.000 | 59.000 | 60.000 |
| cycles:u | 223765.117 | 231601.400 | 237316.017 |
| instructions:u | 170864.200 | 170888.593 | 171080.339 |

#### microagent-http-push-http-pull-static — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9652598 | 155687.065 |
| cycles:u | 10230822 | 165013.258 |
| cache-misses:u | 166883 | 2691.661 |
| branches:u | 2263282 | 36504.548 |
| branch-misses:u | 142004 | 2290.387 |

IPC: 0.943

Branch miss rate: 6.27%

Cache MPKI: 17.289

Raw perf counters:

```text
# started on Mon Dec 14 13:58:34 2026

9652598;;instructions:u;61850580;100.00;;
10230822;;cycles:u;61850580;100.00;;
166883;;cache-misses:u;61850580;100.00;;
2263282;;branches:u;61850580;100.00;;
142004;;branch-misses:u;61850580;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9658544 | 158336.787 |
| cycles:u | 10310724 | 169028.262 |
| cache-misses:u | 165799 | 2718.016 |
| branches:u | 2264898 | 37129.475 |
| branch-misses:u | 142369 | 2333.918 |

IPC: 0.937

Branch miss rate: 6.29%

Cache MPKI: 17.166

Raw perf counters:

```text
# started on Mon Dec 14 13:59:36 2026

9658544;;instructions:u;57471364;100.00;;
10310724;;cycles:u;57471364;100.00;;
165799;;cache-misses:u;57471364;100.00;;
2264898;;branches:u;57471364;100.00;;
142369;;branch-misses:u;57471364;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9658544 | 158336.787 |
| cycles:u | 9345329 | 153202.115 |
| cache-misses:u | 165546 | 2713.869 |
| branches:u | 2264898 | 37129.475 |
| branch-misses:u | 139116 | 2280.590 |

IPC: 1.034

Branch miss rate: 6.14%

Cache MPKI: 17.140

Raw perf counters:

```text
# started on Mon Dec 14 14:00:37 2026

9658544;;instructions:u;69666528;100.00;;
9345329;;cycles:u;69666528;100.00;;
165546;;cache-misses:u;69666528;100.00;;
2264898;;branches:u;69666528;100.00;;
139116;;branch-misses:u;69666528;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9657705 | 158323.033 |
| cycles:u | 10898665 | 178666.639 |
| cache-misses:u | 162958 | 2671.443 |
| branches:u | 2264967 | 37130.607 |
| branch-misses:u | 141123 | 2313.492 |

IPC: 0.886

Branch miss rate: 6.23%

Cache MPKI: 16.873

Raw perf counters:

```text
# started on Mon Dec 14 14:01:39 2026

9657705;;instructions:u;75190809;100.00;;
10898665;;cycles:u;75190809;100.00;;
162958;;cache-misses:u;75190809;100.00;;
2264967;;branches:u;75190809;100.00;;
141123;;branch-misses:u;75190809;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9652596 | 158239.279 |
| cycles:u | 9344946 | 153195.836 |
| cache-misses:u | 172285 | 2824.344 |
| branches:u | 2263290 | 37103.115 |
| branch-misses:u | 140488 | 2303.082 |

IPC: 1.033

Branch miss rate: 6.21%

Cache MPKI: 17.849

Raw perf counters:

```text
# started on Mon Dec 14 14:02:40 2026

9652596;;instructions:u;73759278;100.00;;
9344946;;cycles:u;73759278;100.00;;
172285;;cache-misses:u;73759278;100.00;;
2263290;;branches:u;73759278;100.00;;
140488;;branch-misses:u;73759278;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.142 | 6.231 | 6.286 |
| Cache MPKI | 16.873 | 17.166 | 17.849 |
| IPC | 0.886 | 0.943 | 1.034 |
| branch-misses:u | 2280.590 | 2303.082 | 2333.918 |
| branches:u | 36504.548 | 37129.475 | 37130.607 |
| cache-misses:u | 2671.443 | 2713.869 | 2824.344 |
| collections | 61.000 | 61.000 | 62.000 |
| cycles:u | 153195.836 | 165013.258 | 178666.639 |
| instructions:u | 155687.065 | 158323.033 | 158336.787 |

#### microagent-http-push-http-pull-static — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10031307 | 170022.153 |
| cycles:u | 12446389 | 210955.746 |
| cache-misses:u | 242200 | 4105.085 |
| branches:u | 2342472 | 39702.915 |
| branch-misses:u | 160276 | 2716.542 |

IPC: 0.806

Branch miss rate: 6.84%

Cache MPKI: 24.144

Raw perf counters:

```text
# started on Mon Dec 14 14:03:41 2026

10031307;;instructions:u;79537260;100.00;;
12446389;;cycles:u;79537260;100.00;;
242200;;cache-misses:u;79537260;100.00;;
2342472;;branches:u;79537260;100.00;;
160276;;branch-misses:u;79537260;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036966 | 170118.068 |
| cycles:u | 12343114 | 209205.322 |
| cache-misses:u | 237130 | 4019.153 |
| branches:u | 2344001 | 39728.831 |
| branch-misses:u | 159479 | 2703.034 |

IPC: 0.813

Branch miss rate: 6.80%

Cache MPKI: 23.626

Raw perf counters:

```text
# started on Mon Dec 14 14:04:43 2026

10036966;;instructions:u;78369440;100.00;;
12343114;;cycles:u;78369440;100.00;;
237130;;cache-misses:u;78369440;100.00;;
2344001;;branches:u;78369440;100.00;;
159479;;branch-misses:u;78369440;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036963 | 170118.017 |
| cycles:u | 12490798 | 211708.441 |
| cache-misses:u | 239716 | 4062.983 |
| branches:u | 2343998 | 39728.780 |
| branch-misses:u | 160624 | 2722.441 |

IPC: 0.804

Branch miss rate: 6.85%

Cache MPKI: 23.883

Raw perf counters:

```text
# started on Mon Dec 14 14:05:44 2026

10036963;;instructions:u;78288490;100.00;;
12490798;;cycles:u;78288490;100.00;;
239716;;cache-misses:u;78288490;100.00;;
2343998;;branches:u;78288490;100.00;;
160624;;branch-misses:u;78288490;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10036966 | 170118.068 |
| cycles:u | 12928633 | 219129.373 |
| cache-misses:u | 238842 | 4048.169 |
| branches:u | 2344001 | 39728.831 |
| branch-misses:u | 162950 | 2761.864 |

IPC: 0.776

Branch miss rate: 6.95%

Cache MPKI: 23.796

Raw perf counters:

```text
# started on Mon Dec 14 14:06:46 2026

10036966;;instructions:u;77209642;100.00;;
12928633;;cycles:u;77209642;100.00;;
238842;;cache-misses:u;77209642;100.00;;
2344001;;branches:u;77209642;100.00;;
162950;;branch-misses:u;77209642;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10037920 | 170134.237 |
| cycles:u | 12354734 | 209402.271 |
| cache-misses:u | 241823 | 4098.695 |
| branches:u | 2345299 | 39750.831 |
| branch-misses:u | 159776 | 2708.068 |

IPC: 0.812

Branch miss rate: 6.81%

Cache MPKI: 24.091

Raw perf counters:

```text
# started on Mon Dec 14 14:07:47 2026

10037920;;instructions:u;76360999;100.00;;
12354734;;cycles:u;76360999;100.00;;
241823;;cache-misses:u;76360999;100.00;;
2345299;;branches:u;76360999;100.00;;
159776;;branch-misses:u;76360999;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.804 | 6.842 | 6.952 |
| Cache MPKI | 23.626 | 23.883 | 24.144 |
| IPC | 0.776 | 0.806 | 0.813 |
| branch-misses:u | 2703.034 | 2716.542 | 2761.864 |
| branches:u | 39702.915 | 39728.831 | 39750.831 |
| cache-misses:u | 4019.153 | 4062.983 | 4105.085 |
| collections | 59.000 | 59.000 | 59.000 |
| cycles:u | 209205.322 | 210955.746 | 219129.373 |
| instructions:u | 170022.153 | 170118.068 | 170134.237 |

#### microagent-full-static — STDOUT

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9287151 | 149792.758 |
| cycles:u | 8118393 | 130941.823 |
| cache-misses:u | 119212 | 1922.774 |
| branches:u | 2173986 | 35064.290 |
| branch-misses:u | 127106 | 2050.097 |

IPC: 1.144

Branch miss rate: 5.85%

Cache MPKI: 12.836

Raw perf counters:

```text
# started on Mon Dec 14 14:08:49 2026

9287151;;instructions:u;40735065;100.00;;
8118393;;cycles:u;40735065;100.00;;
119212;;cache-misses:u;40735065;100.00;;
2173986;;branches:u;40735065;100.00;;
127106;;branch-misses:u;40735065;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9288027 | 149806.887 |
| cycles:u | 8217268 | 132536.581 |
| cache-misses:u | 128280 | 2069.032 |
| branches:u | 2173932 | 35063.419 |
| branch-misses:u | 128672 | 2075.355 |

IPC: 1.130

Branch miss rate: 5.92%

Cache MPKI: 13.811

Raw perf counters:

```text
# started on Mon Dec 14 14:09:50 2026

9288027;;instructions:u;42251612;100.00;;
8217268;;cycles:u;42251612;100.00;;
128280;;cache-misses:u;42251612;100.00;;
2173932;;branches:u;42251612;100.00;;
128672;;branch-misses:u;42251612;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9288025 | 149806.855 |
| cycles:u | 8320707 | 134204.952 |
| cache-misses:u | 127429 | 2055.306 |
| branches:u | 2173930 | 35063.387 |
| branch-misses:u | 130372 | 2102.774 |

IPC: 1.116

Branch miss rate: 6.00%

Cache MPKI: 13.720

Raw perf counters:

```text
# started on Mon Dec 14 14:10:51 2026

9288025;;instructions:u;43704341;100.00;;
8320707;;cycles:u;43704341;100.00;;
127429;;cache-misses:u;43704341;100.00;;
2173930;;branches:u;43704341;100.00;;
130372;;branch-misses:u;43704341;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9293973 | 149902.790 |
| cycles:u | 8731226 | 140826.226 |
| cache-misses:u | 120708 | 1946.903 |
| branches:u | 2175538 | 35089.323 |
| branch-misses:u | 129547 | 2089.468 |

IPC: 1.064

Branch miss rate: 5.95%

Cache MPKI: 12.988

Raw perf counters:

```text
# started on Mon Dec 14 14:11:53 2026

9293973;;instructions:u;36336292;100.00;;
8731226;;cycles:u;36336292;100.00;;
120708;;cache-misses:u;36336292;100.00;;
2175538;;branches:u;36336292;100.00;;
129547;;branch-misses:u;36336292;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 62

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9282068 | 149710.774 |
| cycles:u | 9235604 | 148961.355 |
| cache-misses:u | 118390 | 1909.516 |
| branches:u | 2172313 | 35037.306 |
| branch-misses:u | 134445 | 2168.468 |

IPC: 1.005

Branch miss rate: 6.19%

Cache MPKI: 12.755

Raw perf counters:

```text
# started on Mon Dec 14 14:12:54 2026

9282068;;instructions:u;26373995;100.00;;
9235604;;cycles:u;26373995;100.00;;
118390;;cache-misses:u;26373995;100.00;;
2172313;;branches:u;26373995;100.00;;
134445;;branch-misses:u;26373995;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 5.847 | 5.955 | 6.189 |
| Cache MPKI | 12.755 | 12.988 | 13.811 |
| IPC | 1.005 | 1.116 | 1.144 |
| branch-misses:u | 2050.097 | 2089.468 | 2168.468 |
| branches:u | 35037.306 | 35063.419 | 35089.323 |
| cache-misses:u | 1909.516 | 1946.903 | 2069.032 |
| collections | 62.000 | 62.000 | 62.000 |
| cycles:u | 130941.823 | 134204.952 | 148961.355 |
| instructions:u | 149710.774 | 149806.855 | 149902.790 |

#### microagent-full-static — HTTP Push

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9652831 | 158243.131 |
| cycles:u | 9844489 | 161385.066 |
| cache-misses:u | 168840 | 2767.869 |
| branches:u | 2263344 | 37104.000 |
| branch-misses:u | 142841 | 2341.656 |

IPC: 0.981

Branch miss rate: 6.31%

Cache MPKI: 17.491

Raw perf counters:

```text
# started on Mon Dec 14 14:13:55 2026

9652831;;instructions:u;55698345;100.00;;
9844489;;cycles:u;55698345;100.00;;
168840;;cache-misses:u;55698345;100.00;;
2263344;;branches:u;55698345;100.00;;
142841;;branch-misses:u;55698345;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9658588 | 158337.508 |
| cycles:u | 9594019 | 157279.000 |
| cache-misses:u | 172639 | 2830.148 |
| branches:u | 2264905 | 37129.590 |
| branch-misses:u | 140542 | 2303.967 |

IPC: 1.007

Branch miss rate: 6.21%

Cache MPKI: 17.874

Raw perf counters:

```text
# started on Mon Dec 14 14:14:56 2026

9658588;;instructions:u;69116572;100.00;;
9594019;;cycles:u;69116572;100.00;;
172639;;cache-misses:u;69116572;100.00;;
2264905;;branches:u;69116572;100.00;;
140542;;branch-misses:u;69116572;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9665533 | 158451.361 |
| cycles:u | 9904464 | 162368.262 |
| cache-misses:u | 169347 | 2776.180 |
| branches:u | 2267882 | 37178.393 |
| branch-misses:u | 142581 | 2337.393 |

IPC: 0.976

Branch miss rate: 6.29%

Cache MPKI: 17.521

Raw perf counters:

```text
# started on Mon Dec 14 14:15:58 2026

9665533;;instructions:u;63892253;100.00;;
9904464;;cycles:u;63892253;100.00;;
169347;;cache-misses:u;63892253;100.00;;
2267882;;branches:u;63892253;100.00;;
142581;;branch-misses:u;63892253;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9658582 | 158337.410 |
| cycles:u | 9466568 | 155189.639 |
| cache-misses:u | 163378 | 2678.328 |
| branches:u | 2264899 | 37129.492 |
| branch-misses:u | 141562 | 2320.689 |

IPC: 1.020

Branch miss rate: 6.25%

Cache MPKI: 16.915

Raw perf counters:

```text
# started on Mon Dec 14 14:16:59 2026

9658582;;instructions:u;68688775;100.00;;
9466568;;cycles:u;68688775;100.00;;
163378;;cache-misses:u;68688775;100.00;;
2264899;;branches:u;68688775;100.00;;
141562;;branch-misses:u;68688775;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 9652631 | 158239.852 |
| cycles:u | 9384695 | 153847.459 |
| cache-misses:u | 172420 | 2826.557 |
| branches:u | 2263288 | 37103.082 |
| branch-misses:u | 139491 | 2286.738 |

IPC: 1.029

Branch miss rate: 6.16%

Cache MPKI: 17.862

Raw perf counters:

```text
# started on Mon Dec 14 14:18:00 2026

9652631;;instructions:u;70789391;100.00;;
9384695;;cycles:u;70789391;100.00;;
172420;;cache-misses:u;70789391;100.00;;
2263288;;branches:u;70789391;100.00;;
139491;;branch-misses:u;70789391;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.163 | 6.250 | 6.311 |
| Cache MPKI | 16.915 | 17.521 | 17.874 |
| IPC | 0.976 | 1.007 | 1.029 |
| branch-misses:u | 2286.738 | 2320.689 | 2341.656 |
| branches:u | 37103.082 | 37129.492 | 37178.393 |
| cache-misses:u | 2678.328 | 2776.180 | 2830.148 |
| collections | 61.000 | 61.000 | 61.000 |
| cycles:u | 153847.459 | 157279.000 | 162368.262 |
| instructions:u | 158239.852 | 158337.410 | 158451.361 |

#### microagent-full-static — HTTP Pull

##### Trial 1 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10044155 | 170239.915 |
| cycles:u | 12823138 | 217341.322 |
| cache-misses:u | 237796 | 4030.441 |
| branches:u | 2345827 | 39759.780 |
| branch-misses:u | 161625 | 2739.407 |

IPC: 0.783

Branch miss rate: 6.89%

Cache MPKI: 23.675

Raw perf counters:

```text
# started on Mon Dec 14 14:19:02 2026

10044155;;instructions:u;70083303;100.00;;
12823138;;cycles:u;70083303;100.00;;
237796;;cache-misses:u;70083303;100.00;;
2345827;;branches:u;70083303;100.00;;
161625;;branch-misses:u;70083303;100.00;;
```

##### Trial 2 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10038488 | 170143.864 |
| cycles:u | 12644095 | 214306.695 |
| cache-misses:u | 243088 | 4120.136 |
| branches:u | 2344290 | 39733.729 |
| branch-misses:u | 161317 | 2734.186 |

IPC: 0.794

Branch miss rate: 6.88%

Cache MPKI: 24.216

Raw perf counters:

```text
# started on Mon Dec 14 14:20:03 2026

10038488;;instructions:u;66088042;100.00;;
12644095;;cycles:u;66088042;100.00;;
243088;;cache-misses:u;66088042;100.00;;
2344290;;branches:u;66088042;100.00;;
161317;;branch-misses:u;66088042;100.00;;
```

##### Trial 3 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10032844 | 170048.203 |
| cycles:u | 12652458 | 214448.441 |
| cache-misses:u | 243038 | 4119.288 |
| branches:u | 2342761 | 39707.814 |
| branch-misses:u | 161821 | 2742.729 |

IPC: 0.793

Branch miss rate: 6.91%

Cache MPKI: 24.224

Raw perf counters:

```text
# started on Mon Dec 14 14:21:04 2026

10032844;;instructions:u;71352408;100.00;;
12652458;;cycles:u;71352408;100.00;;
243038;;cache-misses:u;71352408;100.00;;
2342761;;branches:u;71352408;100.00;;
161821;;branch-misses:u;71352408;100.00;;
```

##### Trial 4 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10038491 | 170143.915 |
| cycles:u | 12839771 | 217623.237 |
| cache-misses:u | 241909 | 4100.153 |
| branches:u | 2344293 | 39733.780 |
| branch-misses:u | 164342 | 2785.458 |

IPC: 0.782

Branch miss rate: 7.01%

Cache MPKI: 24.098

Raw perf counters:

```text
# started on Mon Dec 14 14:22:06 2026

10038491;;instructions:u;65631961;100.00;;
12839771;;cycles:u;65631961;100.00;;
241909;;cache-misses:u;65631961;100.00;;
2344293;;branches:u;65631961;100.00;;
164342;;branch-misses:u;65631961;100.00;;
```

##### Trial 5 / 5

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| Event | Total | Per collection |
| --- | ---: | ---: |
| instructions:u | 10038488 | 170143.864 |
| cycles:u | 12838516 | 217601.966 |
| cache-misses:u | 239367 | 4057.068 |
| branches:u | 2344290 | 39733.729 |
| branch-misses:u | 163668 | 2774.034 |

IPC: 0.782

Branch miss rate: 6.98%

Cache MPKI: 23.845

Raw perf counters:

```text
# started on Mon Dec 14 14:23:07 2026

10038488;;instructions:u;70193426;100.00;;
12838516;;cycles:u;70193426;100.00;;
239367;;cache-misses:u;70193426;100.00;;
2344290;;branches:u;70193426;100.00;;
163668;;branch-misses:u;70193426;100.00;;
```

##### Summary

Valid trials: 5 / 5

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| Branch miss rate (%) | 6.881 | 6.907 | 7.010 |
| Cache MPKI | 23.675 | 24.098 | 24.224 |
| IPC | 0.782 | 0.783 | 0.794 |
| branch-misses:u | 2734.186 | 2742.729 | 2785.458 |
| branches:u | 39707.814 | 39733.729 | 39759.780 |
| cache-misses:u | 4030.441 | 4100.153 | 4120.136 |
| collections | 59.000 | 59.000 | 59.000 |
| cycles:u | 214306.695 | 217341.322 | 217623.237 |
| instructions:u | 170048.203 | 170143.864 | 170239.915 |

## 3. System calls

#### microagent-stdout — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| fcntl | 3 | 0.049 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| newfstatat | 2 | 0.033 |
| set_robust_list | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| getrandom | 2 | 0.033 |
| rseq | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 27.94    0.007224          16       434           read
 22.53    0.005824          18       310           openat
 11.26    0.002912           9       310           close
  9.86    0.002550           8       310           fstat
  6.92    0.001789          14       122           lseek
  5.70    0.001475          12       122           rt_sigprocmask
  5.60    0.001447          23        61         1 pselect6
  5.45    0.001408          11       122           getdents64
  3.14    0.000811           9        82           write
  1.45    0.000374           6        62           getpid
  0.09    0.000024          24         1         1 rt_sigreturn
  0.07    0.000017           5         3           fcntl
  0.00    0.000000           0         8           mmap
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         3           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
  0.00    0.000000           0         2           newfstatat
  0.00    0.000000           0         1           set_robust_list
  0.00    0.000000           0         1           prlimit64
  0.00    0.000000           0         2           getrandom
  0.00    0.000000           0         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.025855          13      1968         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| fcntl | 3 | 0.049 |
| brk | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| getrandom | 2 | 0.033 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| rseq | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 26.40    0.008224          18       434           read
 22.50    0.007007          22       310           openat
 12.14    0.003783          12       310           close
 10.03    0.003123          10       310           fstat
  6.60    0.002055          16       122           lseek
  5.80    0.001807          14       122           getdents64
  5.09    0.001585          12       122           rt_sigprocmask
  4.22    0.001314          21        61         1 pselect6
  3.53    0.001099          13        82           write
  1.54    0.000480           7        62           getpid
  1.03    0.000320         320         1           execve
  0.44    0.000137          17         8           mmap
  0.12    0.000038          12         3           mprotect
  0.11    0.000035          17         2           newfstatat
  0.09    0.000028           9         3           fcntl
  0.08    0.000026           8         3           brk
  0.07    0.000022          22         1         1 rt_sigreturn
  0.04    0.000013           4         3           rt_sigaction
  0.04    0.000013          13         1         1 access
  0.03    0.000010           5         2           getrandom
  0.02    0.000006           6         1           uname
  0.02    0.000006           6         1           prlimit64
  0.02    0.000005           5         1           arch_prctl
  0.02    0.000005           5         1           rseq
  0.01    0.000004           4         1           set_tid_address
  0.01    0.000004           4         1           set_robust_list
------ ----------- ----------- --------- --------- ----------------
100.00    0.031149          15      1968         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| fcntl | 3 | 0.049 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| newfstatat | 2 | 0.033 |
| set_robust_list | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| getrandom | 2 | 0.033 |
| rseq | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 28.65    0.008589          19       434           read
 22.24    0.006668          21       310           openat
 11.86    0.003554          11       310           close
  9.79    0.002936           9       310           fstat
  6.68    0.002002          16       122           lseek
  5.86    0.001756          14       122           rt_sigprocmask
  5.42    0.001626          26        61         1 pselect6
  4.97    0.001491          12       122           getdents64
  3.01    0.000903          11        82           write
  1.35    0.000406           6        62           getpid
  0.09    0.000026          26         1         1 rt_sigreturn
  0.07    0.000020           6         3           fcntl
  0.00    0.000000           0         8           mmap
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         3           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
  0.00    0.000000           0         2           newfstatat
  0.00    0.000000           0         1           set_robust_list
  0.00    0.000000           0         1           prlimit64
  0.00    0.000000           0         2           getrandom
  0.00    0.000000           0         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.029977          15      1968         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.049 | 0.049 | 0.049 |
| close | 5.082 | 5.082 | 5.082 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 0.049 | 0.049 | 0.049 |
| fstat | 5.082 | 5.082 | 5.082 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.033 | 0.033 | 0.033 |
| lseek | 2.000 | 2.000 | 2.000 |
| mmap | 0.131 | 0.131 | 0.131 |
| mprotect | 0.049 | 0.049 | 0.049 |
| newfstatat | 0.033 | 0.033 | 0.033 |
| openat | 5.082 | 5.082 | 5.082 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.115 | 7.115 | 7.115 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.000 | 2.000 | 2.000 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.262 | 32.262 | 32.262 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.344 | 1.344 | 1.344 |

#### microagent-http-push — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| connect | 61 | 1.000 |
| close | 371 | 6.082 |
| write | 207 | 3.393 |
| fstat | 310 | 5.082 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 244 | 4.000 |
| lseek | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| execve | 1 | 0.016 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| getrandom | 2 | 0.033 |
| set_robust_list | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| access | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| rseq | 1 | 0.016 |
| brk | 3 | 0.049 |
| arch_prctl | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| uname | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 16.73    0.009640          22       434           read
 14.34    0.008262          26       310           openat
 10.41    0.005999          98        61        61 connect
 10.11    0.005826          15       371           close
  7.76    0.004473          21       207           write
  6.38    0.003676          11       310           fstat
  5.63    0.003246          53        61           sendmsg
  4.66    0.002683          10       244           rt_sigprocmask
  4.42    0.002549          20       122           lseek
  3.16    0.001823          29        61           recvfrom
  2.98    0.001717          14       122           getdents64
  2.72    0.001567          25        61           socket
  2.40    0.001383          22        61         1 pselect6
  1.98    0.001142           9       122           setsockopt
  1.32    0.000759          12        61           ppoll
  1.14    0.000658         658         1           execve
  1.11    0.000642          10        61           getsockopt
  0.97    0.000561           9        61           fcntl
  0.74    0.000427           6        62           getpid
  0.41    0.000238          29         8           mmap
  0.22    0.000127          42         3           mprotect
  0.09    0.000050          25         2           newfstatat
  0.06    0.000035          35         1         1 rt_sigreturn
  0.06    0.000035          17         2           getrandom
  0.04    0.000021          21         1           set_robust_list
  0.03    0.000019          19         1           set_tid_address
  0.03    0.000017          17         1         1 access
  0.03    0.000016          16         1           prlimit64
  0.03    0.000016          16         1           rseq
  0.02    0.000010           3         3           brk
  0.02    0.000010          10         1           arch_prctl
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.057627          20      2822        64 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| connect | 61 | 1.000 |
| close | 371 | 6.082 |
| write | 207 | 3.393 |
| sendmsg | 61 | 1.000 |
| fstat | 310 | 5.082 |
| rt_sigprocmask | 244 | 4.000 |
| lseek | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| newfstatat | 2 | 0.033 |
| getrandom | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| brk | 3 | 0.049 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| mprotect | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 16.79    0.010950          25       434           read
 13.79    0.008991          29       310           openat
 10.43    0.006803         111        61        61 connect
  9.77    0.006375          17       371           close
  7.58    0.004942          23       207           write
  5.97    0.003895          63        61           sendmsg
  5.95    0.003883          12       310           fstat
  5.12    0.003340          13       244           rt_sigprocmask
  4.66    0.003040          24       122           lseek
  3.20    0.002090          34        61           recvfrom
  2.99    0.001947          15       122           getdents64
  2.91    0.001901          31        61           socket
  2.46    0.001603          26        61         1 pselect6
  2.17    0.001417          11       122           setsockopt
  1.49    0.000973          15        61           ppoll
  1.30    0.000846          13        61           getsockopt
  1.04    0.000681          11        61           fcntl
  0.96    0.000623         623         1           execve
  0.80    0.000519           8        62           getpid
  0.34    0.000220          27         8           mmap
  0.07    0.000043          21         2           newfstatat
  0.06    0.000036          18         2           getrandom
  0.05    0.000035          35         1         1 rt_sigreturn
  0.02    0.000015          15         1         1 access
  0.02    0.000013          13         1           arch_prctl
  0.02    0.000010           3         3           brk
  0.02    0.000010          10         1           set_robust_list
  0.02    0.000010          10         1           rseq
  0.01    0.000009           9         1           set_tid_address
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.065220          23      2822        64 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| connect | 61 | 1.000 |
| close | 371 | 6.082 |
| write | 207 | 3.393 |
| fstat | 310 | 5.082 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 244 | 4.000 |
| lseek | 122 | 2.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 2 | 0.033 |
| access | 1 | 0.016 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| rseq | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| execve | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.42    0.011739          27       434           read
 14.57    0.009815          31       310           openat
 10.53    0.007092         116        61        61 connect
 10.41    0.007013          18       371           close
  6.60    0.004447          21       207           write
  6.32    0.004260          13       310           fstat
  5.25    0.003539          58        61           sendmsg
  4.80    0.003236          13       244           rt_sigprocmask
  4.71    0.003171          25       122           lseek
  3.36    0.002263          18       122           getdents64
  3.01    0.002026          33        61           recvfrom
  2.75    0.001851          30        61           socket
  2.68    0.001807          29        61         1 pselect6
  2.01    0.001356          11       122           setsockopt
  1.47    0.000993          16        61           ppoll
  1.18    0.000798          13        61           getsockopt
  1.00    0.000677          11        61           fcntl
  0.93    0.000626          10        62           getpid
  0.49    0.000333          41         8           mmap
  0.12    0.000084          28         3           mprotect
  0.11    0.000073          36         2           newfstatat
  0.07    0.000045          15         3           brk
  0.04    0.000029           9         3           rt_sigaction
  0.04    0.000025          12         2           getrandom
  0.02    0.000015          15         1         1 access
  0.02    0.000011          11         1           uname
  0.02    0.000011          11         1           prlimit64
  0.02    0.000011          11         1           rseq
  0.01    0.000010          10         1           arch_prctl
  0.01    0.000010          10         1           set_tid_address
  0.01    0.000009           9         1           set_robust_list
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.067375          23      2822        64 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.049 | 0.049 | 0.049 |
| close | 6.082 | 6.082 | 6.082 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.000 | 1.000 | 1.000 |
| fstat | 5.082 | 5.082 | 5.082 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.033 | 0.033 | 0.033 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 2.000 | 2.000 | 2.000 |
| mmap | 0.131 | 0.131 | 0.131 |
| mprotect | 0.049 | 0.049 | 0.049 |
| newfstatat | 0.033 | 0.033 | 0.033 |
| openat | 5.082 | 5.082 | 5.082 |
| ppoll | 1.000 | 1.000 | 1.000 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.115 | 7.115 | 7.115 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.000 | 4.000 | 4.000 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.262 | 46.262 | 46.262 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 3.393 | 3.393 | 3.393 |

#### microagent-http-pull — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| write | 21 | 0.356 |
| mprotect | 14 | 0.237 |
| newfstatat | 14 | 0.237 |
| brk | 4 | 0.068 |
| bind | 1 | 0.017 |
| socket | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| rt_sigaction | 3 | 0.051 |
| fcntl | 2 | 0.034 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| rseq | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.38    0.007698          17       437           read
 12.54    0.005254          16       313           openat
 11.35    0.004752          26       178         1 pselect6
 10.66    0.004466          11       373           close
  9.47    0.003967          11       358           rt_sigprocmask
  6.21    0.002600           8       314           fstat
  5.48    0.002296          38        59           sendmsg
  5.20    0.002179          18       121           lseek
  4.71    0.001972          33        59           accept4
  4.53    0.001898          32        59           shutdown
  3.54    0.001481          12       118           getdents64
  3.48    0.001456          12       118           recvfrom
  1.20    0.000503           8        60           setsockopt
  1.00    0.000419           6        60           getpid
  0.91    0.000380           6        57           mmap
  0.44    0.000186           8        21           write
  0.43    0.000180          12        14           mprotect
  0.14    0.000060           4        14           newfstatat
  0.09    0.000039           9         4           brk
  0.04    0.000018          18         1           bind
  0.04    0.000017          17         1           socket
  0.04    0.000015           5         3           getrandom
  0.02    0.000010           3         3           rt_sigaction
  0.02    0.000009           4         2           fcntl
  0.01    0.000006           6         1           listen
  0.01    0.000006           6         1           uname
  0.01    0.000006           6         1           prlimit64
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.01    0.000003           3         1           rseq
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.041886          15      2757         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| mprotect | 14 | 0.237 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| brk | 4 | 0.068 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| fcntl | 2 | 0.034 |
| prlimit64 | 1 | 0.017 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| rseq | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.07    0.007925          18       437           read
 13.51    0.005614          17       313           openat
 10.62    0.004414          24       178         1 pselect6
 10.51    0.004369          11       373           close
  9.43    0.003920          10       358           rt_sigprocmask
  6.21    0.002581           8       314           fstat
  5.36    0.002229          37        59           sendmsg
  4.95    0.002057          17       121           lseek
  4.45    0.001848          31        59           accept4
  4.30    0.001789          30        59           shutdown
  3.66    0.001523          12       118           getdents64
  3.58    0.001488          12       118           recvfrom
  1.21    0.000505           8        60           setsockopt
  1.08    0.000449           7        60           getpid
  0.71    0.000297           5        57           mmap
  0.61    0.000252          18        14           mprotect
  0.35    0.000144           6        21           write
  0.09    0.000038           2        14           newfstatat
  0.05    0.000022           5         4           brk
  0.05    0.000022           7         3           rt_sigaction
  0.03    0.000014          14         1           socket
  0.03    0.000012          12         1           bind
  0.03    0.000012           4         3           getrandom
  0.02    0.000010           5         2           fcntl
  0.01    0.000006           6         1           prlimit64
  0.01    0.000005           5         1           listen
  0.01    0.000005           5         1           uname
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000004           4         1           set_tid_address
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           set_robust_list
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.041565          15      2757         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| close | 373 | 6.322 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| lseek | 121 | 2.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| mprotect | 14 | 0.237 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| brk | 4 | 0.068 |
| getrandom | 3 | 0.051 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| bind | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| arch_prctl | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| rseq | 1 | 0.017 |
| listen | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| uname | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.07    0.008605          19       437           read
 13.45    0.006069          19       313           openat
 10.90    0.004918          13       373           close
 10.42    0.004700          26       178         1 pselect6
  9.68    0.004369          12       358           rt_sigprocmask
  6.54    0.002952           9       314           fstat
  5.15    0.002324          19       121           lseek
  5.12    0.002311          39        59           sendmsg
  4.67    0.002106          35        59           accept4
  3.91    0.001762          29        59           shutdown
  3.65    0.001645          13       118           getdents64
  3.35    0.001511          12       118           recvfrom
  1.22    0.000549           9        60           setsockopt
  1.00    0.000450           7        60           getpid
  0.66    0.000300           5        57           mmap
  0.53    0.000240          17        14           mprotect
  0.33    0.000151           7        21           write
  0.10    0.000044           3        14           newfstatat
  0.04    0.000017           4         4           brk
  0.03    0.000015           5         3           getrandom
  0.03    0.000012          12         1         1 rt_sigreturn
  0.02    0.000010          10         1           socket
  0.02    0.000009           3         3           rt_sigaction
  0.02    0.000008           8         1           bind
  0.01    0.000006           6         1           set_tid_address
  0.01    0.000005           2         2           fcntl
  0.01    0.000005           5         1           arch_prctl
  0.01    0.000005           5         1           set_robust_list
  0.01    0.000005           5         1           rseq
  0.01    0.000004           4         1           listen
  0.01    0.000004           4         1           prlimit64
  0.01    0.000003           3         1           uname
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.045114          16      2757         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| access | 0.017 | 0.017 | 0.017 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.068 | 0.068 | 0.068 |
| close | 6.322 | 6.322 | 6.322 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 0.034 | 0.034 | 0.034 |
| fstat | 5.322 | 5.322 | 5.322 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| getrandom | 0.051 | 0.051 | 0.051 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 2.051 | 2.051 | 2.051 |
| mmap | 0.966 | 0.966 | 0.966 |
| mprotect | 0.237 | 0.237 | 0.237 |
| newfstatat | 0.237 | 0.237 | 0.237 |
| openat | 5.305 | 5.305 | 5.305 |
| prlimit64 | 0.017 | 0.017 | 0.017 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 7.407 | 7.407 | 7.407 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rseq | 0.017 | 0.017 | 0.017 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.068 | 6.068 | 6.068 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.017 | 0.017 | 0.017 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 46.729 | 46.729 | 46.729 |
| uname | 0.017 | 0.017 | 0.017 |
| write | 0.356 | 0.356 | 0.356 |

#### microagent-stdout-http-push — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| mmap | 8 | 0.131 |
| fcntl | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| brk | 3 | 0.049 |
| getrandom | 2 | 0.033 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| mprotect | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 27.49    0.010151          23       434           read
 22.49    0.008304          26       310           openat
 11.45    0.004227          13       310           close
 10.39    0.003838          12       310           fstat
  7.71    0.002847          23       122           lseek
  5.77    0.002132          17       122           rt_sigprocmask
  5.05    0.001866          15       122           getdents64
  4.57    0.001687          27        61         1 pselect6
  2.81    0.001038          12        82           write
  1.34    0.000495           7        62           getpid
  0.36    0.000132         132         1           execve
  0.33    0.000122          15         8           mmap
  0.09    0.000035          11         3           fcntl
  0.05    0.000017           8         2           newfstatat
  0.04    0.000014          14         1         1 rt_sigreturn
  0.02    0.000006           6         1         1 access
  0.01    0.000003           1         3           brk
  0.01    0.000003           1         2           getrandom
  0.01    0.000002           2         1           arch_prctl
  0.01    0.000002           2         1           set_tid_address
  0.01    0.000002           2         1           set_robust_list
  0.01    0.000002           2         1           rseq
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.036925          18      1968         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| fcntl | 3 | 0.049 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| newfstatat | 2 | 0.033 |
| set_robust_list | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| getrandom | 2 | 0.033 |
| rseq | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 28.76    0.009929          22       434           read
 23.08    0.007969          25       310           openat
 12.11    0.004179          13       310           close
  9.87    0.003407          10       310           fstat
  8.66    0.002989          24       122           lseek
  4.81    0.001660          13       122           rt_sigprocmask
  4.80    0.001656          27        61         1 pselect6
  4.46    0.001538          12       122           getdents64
  2.22    0.000766           9        82           write
  1.22    0.000420           6        62           getpid
  0.03    0.000009           3         3           fcntl
  0.00    0.000000           0         8           mmap
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         3           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
  0.00    0.000000           0         2           newfstatat
  0.00    0.000000           0         1           set_robust_list
  0.00    0.000000           0         1           prlimit64
  0.00    0.000000           0         2           getrandom
  0.00    0.000000           0         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.034522          17      1968         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 310 | 5.082 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| rt_sigprocmask | 122 | 2.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| fcntl | 3 | 0.049 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 2 | 0.033 |
| access | 1 | 0.016 |
| newfstatat | 2 | 0.033 |
| prlimit64 | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| uname | 1 | 0.016 |
| execve | 1 | 0.016 |
| total | 1968 | 32.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 28.63    0.008445          19       434           read
 22.24    0.006560          21       310           openat
 11.60    0.003421          11       310           close
  9.89    0.002917           9       310           fstat
  6.76    0.001994          16       122           lseek
  5.64    0.001662          13       122           rt_sigprocmask
  5.06    0.001492          12       122           getdents64
  4.79    0.001412          23        61         1 pselect6
  3.09    0.000910          11        82           write
  1.42    0.000418           6        62           getpid
  0.32    0.000095          11         8           mmap
  0.13    0.000039          13         3           mprotect
  0.12    0.000035          35         1         1 rt_sigreturn
  0.06    0.000017           5         3           fcntl
  0.04    0.000011           3         3           brk
  0.04    0.000011           3         3           rt_sigaction
  0.04    0.000011           5         2           getrandom
  0.02    0.000007           7         1         1 access
  0.02    0.000007           3         2           newfstatat
  0.02    0.000006           6         1           prlimit64
  0.02    0.000005           5         1           arch_prctl
  0.02    0.000005           5         1           set_tid_address
  0.02    0.000005           5         1           set_robust_list
  0.02    0.000005           5         1           rseq
  0.01    0.000003           3         1           uname
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.029493          14      1968         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.049 | 0.049 | 0.049 |
| close | 5.082 | 5.082 | 5.082 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 0.049 | 0.049 | 0.049 |
| fstat | 5.082 | 5.082 | 5.082 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.033 | 0.033 | 0.033 |
| lseek | 2.000 | 2.000 | 2.000 |
| mmap | 0.131 | 0.131 | 0.131 |
| mprotect | 0.049 | 0.049 | 0.049 |
| newfstatat | 0.033 | 0.033 | 0.033 |
| openat | 5.082 | 5.082 | 5.082 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.115 | 7.115 | 7.115 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.000 | 2.000 | 2.000 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.262 | 32.262 | 32.262 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.344 | 1.344 | 1.344 |

#### microagent-stdout-http-push — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 371 | 6.082 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 310 | 5.082 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 244 | 4.000 |
| lseek | 122 | 2.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| access | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| rseq | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.45    0.009957          22       434           read
 14.76    0.008426          27       310           openat
 10.28    0.005868          15       371           close
  9.95    0.005680          93        61        61 connect
  6.62    0.003776          18       207           write
  6.60    0.003769          12       310           fstat
  5.28    0.003011          49        61           sendmsg
  4.76    0.002716          11       244           rt_sigprocmask
  4.57    0.002607          21       122           lseek
  2.94    0.001677          13       122           getdents64
  2.88    0.001641          26        61           recvfrom
  2.76    0.001574          25        61           socket
  2.30    0.001314          10       122           setsockopt
  2.05    0.001169          19        61         1 pselect6
  1.40    0.000800          13        61           ppoll
  1.19    0.000681          11        61           getsockopt
  1.08    0.000617         617         1           execve
  1.08    0.000614          10        61           fcntl
  0.86    0.000491           7        62           getpid
  0.43    0.000247          30         8           mmap
  0.25    0.000145          48         3           mprotect
  0.13    0.000073          36         2           newfstatat
  0.09    0.000049          16         3           brk
  0.05    0.000028           9         3           rt_sigaction
  0.05    0.000027          13         2           getrandom
  0.04    0.000025          25         1         1 rt_sigreturn
  0.03    0.000019          19         1           prlimit64
  0.03    0.000016          16         1         1 access
  0.02    0.000013          13         1           uname
  0.02    0.000012          12         1           arch_prctl
  0.02    0.000011          11         1           rseq
  0.02    0.000009           9         1           set_tid_address
  0.02    0.000009           9         1           set_robust_list
------ ----------- ----------- --------- --------- ----------------
100.00    0.057071          20      2822        64 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| connect | 61 | 1.000 |
| close | 371 | 6.082 |
| write | 207 | 3.393 |
| fstat | 310 | 5.082 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 244 | 4.000 |
| lseek | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mmap | 8 | 0.131 |
| mprotect | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 2 | 0.033 |
| uname | 1 | 0.016 |
| access | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| brk | 3 | 0.049 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.66    0.010454          24       434           read
 14.24    0.008428          27       310           openat
 10.04    0.005944          97        61        61 connect
  9.81    0.005805          15       371           close
  7.47    0.004420          21       207           write
  6.31    0.003734          12       310           fstat
  5.66    0.003350          54        61           sendmsg
  5.16    0.003056          12       244           rt_sigprocmask
  3.97    0.002348          19       122           lseek
  3.24    0.001916          31        61           recvfrom
  2.98    0.001761          14       122           getdents64
  2.62    0.001551          25        61           socket
  2.26    0.001339          10       122           setsockopt
  2.18    0.001288          21        61         1 pselect6
  1.40    0.000830          13        61           ppoll
  1.21    0.000715          11        61           getsockopt
  1.10    0.000654         654         1           execve
  1.05    0.000622          10        61           fcntl
  0.73    0.000431           6        62           getpid
  0.41    0.000244          30         8           mmap
  0.13    0.000076          25         3           mprotect
  0.11    0.000065          32         2           newfstatat
  0.08    0.000045          15         3           rt_sigaction
  0.04    0.000024          12         2           getrandom
  0.03    0.000016          16         1           uname
  0.03    0.000015          15         1         1 access
  0.02    0.000011          11         1           prlimit64
  0.02    0.000010           3         3           brk
  0.02    0.000010          10         1           arch_prctl
  0.02    0.000010          10         1           set_tid_address
  0.02    0.000010          10         1           set_robust_list
  0.02    0.000010          10         1           rseq
  0.00    0.000000           0         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.059192          20      2822        64 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 434 | 7.115 |
| openat | 310 | 5.082 |
| close | 371 | 6.082 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 310 | 5.082 |
| lseek | 122 | 2.000 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 244 | 4.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| ppoll | 61 | 1.000 |
| execve | 1 | 0.016 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mprotect | 3 | 0.049 |
| mmap | 8 | 0.131 |
| brk | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| newfstatat | 2 | 0.033 |
| getrandom | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| total | 2822 | 46.262 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.25    0.010151          23       434           read
 15.26    0.008488          27       310           openat
 10.64    0.005915          15       371           close
  9.61    0.005344          87        61        61 connect
  6.98    0.003884          18       207           write
  6.54    0.003636          11       310           fstat
  5.03    0.002800          22       122           lseek
  4.86    0.002702          44        61           sendmsg
  4.42    0.002460          10       244           rt_sigprocmask
  3.04    0.001693          13       122           getdents64
  2.86    0.001592          26        61           recvfrom
  2.71    0.001509          24        61           socket
  1.92    0.001068           8       122           setsockopt
  1.88    0.001048          17        61         1 pselect6
  1.31    0.000730          11        61           ppoll
  1.10    0.000613         613         1           execve
  1.02    0.000566           9        61           getsockopt
  0.93    0.000515           8        61           fcntl
  0.89    0.000497           8        62           getpid
  0.13    0.000074          24         3           mprotect
  0.11    0.000062           7         8           mmap
  0.08    0.000046          15         3           brk
  0.08    0.000043          14         3           rt_sigaction
  0.08    0.000042          21         2           newfstatat
  0.05    0.000026          13         2           getrandom
  0.04    0.000021          21         1         1 rt_sigreturn
  0.03    0.000019          19         1         1 access
  0.03    0.000016          16         1           prlimit64
  0.02    0.000013          13         1           arch_prctl
  0.02    0.000012          12         1           uname
  0.02    0.000009           9         1           set_tid_address
  0.02    0.000009           9         1           set_robust_list
  0.02    0.000009           9         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.055612          19      2822        64 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.049 | 0.049 | 0.049 |
| close | 6.082 | 6.082 | 6.082 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.000 | 1.000 | 1.000 |
| fstat | 5.082 | 5.082 | 5.082 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.033 | 0.033 | 0.033 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 2.000 | 2.000 | 2.000 |
| mmap | 0.131 | 0.131 | 0.131 |
| mprotect | 0.049 | 0.049 | 0.049 |
| newfstatat | 0.033 | 0.033 | 0.033 |
| openat | 5.082 | 5.082 | 5.082 |
| ppoll | 1.000 | 1.000 | 1.000 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.115 | 7.115 | 7.115 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.000 | 4.000 | 4.000 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.262 | 46.262 | 46.262 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 3.393 | 3.393 | 3.393 |

#### microagent-stdout-http-pull — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| rt_sigprocmask | 124 | 2.033 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| mmap | 57 | 0.934 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| rt_sigreturn | 1 | 0.016 |
| brk | 4 | 0.066 |
| fcntl | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rseq | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 27.49    0.009882          22       449           read
 22.27    0.008007          24       322           openat
 11.59    0.004167          12       322           close
 10.57    0.003800          11       322           fstat
  6.86    0.002468          20       123           lseek
  5.52    0.001983          15       124           rt_sigprocmask
  4.86    0.001746          14       122           getdents64
  4.75    0.001707          27        61         1 pselect6
  2.75    0.000990          12        82           write
  1.34    0.000482           7        62           getpid
  1.25    0.000448           7        57           mmap
  0.34    0.000123           8        14           mprotect
  0.16    0.000059           4        14           newfstatat
  0.09    0.000032          32         1         1 rt_sigreturn
  0.07    0.000025           6         4           brk
  0.03    0.000012           4         3           fcntl
  0.03    0.000011           3         3           getrandom
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000002           2         1           set_robust_list
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.035954          17      2096         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| rt_sigprocmask | 124 | 2.033 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| mmap | 57 | 0.934 |
| mprotect | 14 | 0.230 |
| rt_sigreturn | 1 | 0.016 |
| fcntl | 3 | 0.049 |
| newfstatat | 14 | 0.230 |
| arch_prctl | 1 | 0.016 |
| getrandom | 3 | 0.049 |
| rseq | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 27.07    0.010833          24       449           read
 22.78    0.009115          28       322           openat
 12.53    0.005015          15       322           close
  9.96    0.003987          12       322           fstat
  7.35    0.002942          23       123           lseek
  5.37    0.002147          17       122           getdents64
  5.30    0.002121          34        61         1 pselect6
  5.00    0.002002          16       124           rt_sigprocmask
  2.27    0.000908          11        82           write
  1.52    0.000608           9        62           getpid
  0.38    0.000153           2        57           mmap
  0.27    0.000108           7        14           mprotect
  0.06    0.000026          26         1         1 rt_sigreturn
  0.04    0.000017           5         3           fcntl
  0.04    0.000015           1        14           newfstatat
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000004           1         3           getrandom
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.00    0.000000           0         4           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.040015          19      2096         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| rt_sigprocmask | 124 | 2.033 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| mmap | 57 | 0.934 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| newfstatat | 14 | 0.230 |
| fcntl | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| rseq | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| mprotect | 14 | 0.230 |
| brk | 4 | 0.066 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 26.58    0.010634          23       449           read
 21.79    0.008718          27       322           openat
 11.55    0.004621          14       322           close
  9.62    0.003849          11       322           fstat
  7.02    0.002808          22       123           lseek
  4.72    0.001887          15       124           rt_sigprocmask
  4.45    0.001780          14       122           getdents64
  4.36    0.001745          28        61         1 pselect6
  4.35    0.001741          30        57           mmap
  3.16    0.001266          15        82           write
  1.39    0.000557           8        62           getpid
  0.61    0.000244          17        14           newfstatat
  0.08    0.000033          11         3           fcntl
  0.07    0.000029           9         3           rt_sigaction
  0.06    0.000023           7         3           getrandom
  0.05    0.000020          20         1         1 rt_sigreturn
  0.03    0.000012          12         1           uname
  0.03    0.000012          12         1           arch_prctl
  0.03    0.000011          11         1           set_tid_address
  0.02    0.000010          10         1           rseq
  0.02    0.000009           9         1           set_robust_list
  0.00    0.000000           0        14           mprotect
  0.00    0.000000           0         4           brk
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.040009          19      2096         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.066 | 0.066 | 0.066 |
| close | 5.279 | 5.279 | 5.279 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 0.049 | 0.049 | 0.049 |
| fstat | 5.279 | 5.279 | 5.279 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.049 | 0.049 | 0.049 |
| lseek | 2.016 | 2.016 | 2.016 |
| mmap | 0.934 | 0.934 | 0.934 |
| mprotect | 0.230 | 0.230 | 0.230 |
| newfstatat | 0.230 | 0.230 | 0.230 |
| openat | 5.279 | 5.279 | 5.279 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.361 | 7.361 | 7.361 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.033 | 2.033 | 2.033 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 34.361 | 34.361 | 34.361 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.344 | 1.344 | 1.344 |

#### microagent-stdout-http-pull — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| mprotect | 14 | 0.237 |
| brk | 4 | 0.068 |
| socket | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| getrandom | 3 | 0.051 |
| bind | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| listen | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| rseq | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.97    0.008703          19       437           read
 13.03    0.006307          20       313           openat
 11.13    0.005389          30       178         1 pselect6
 10.79    0.005222          14       373           close
  9.39    0.004548          12       358           rt_sigprocmask
  6.35    0.003076           9       314           fstat
  5.88    0.002848          48        59           sendmsg
  5.18    0.002508          20       121           lseek
  4.79    0.002319          39        59           shutdown
  4.47    0.002166          36        59           accept4
  3.68    0.001783          15       118           getdents64
  3.39    0.001642          13       118           recvfrom
  1.46    0.000709          11        60           setsockopt
  0.95    0.000458           7        60           getpid
  0.86    0.000417           7        57           mmap
  0.26    0.000127           6        21           write
  0.11    0.000055           3        14           newfstatat
  0.10    0.000050           3        14           mprotect
  0.03    0.000015           3         4           brk
  0.03    0.000014          14         1           socket
  0.02    0.000012           4         3           rt_sigaction
  0.02    0.000012           4         3           getrandom
  0.02    0.000010          10         1           bind
  0.02    0.000008           4         2           fcntl
  0.01    0.000005           5         1           listen
  0.01    0.000003           3         1         1 rt_sigreturn
  0.01    0.000003           3         1           uname
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           rseq
  0.00    0.000002           2         1           set_tid_address
  0.00    0.000002           2         1           set_robust_list
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.048419          17      2757         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| getdents64 | 118 | 2.000 |
| mmap | 57 | 0.966 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| mprotect | 14 | 0.237 |
| getrandom | 3 | 0.051 |
| brk | 4 | 0.068 |
| socket | 1 | 0.017 |
| access | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| bind | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| rseq | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| execve | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.21    0.008342          19       437           read
 13.00    0.005953          19       313           openat
 10.92    0.005003          28       178         1 pselect6
 10.38    0.004752          12       373           close
  9.57    0.004381          12       358           rt_sigprocmask
  6.20    0.002840           9       314           fstat
  5.42    0.002481          42        59           sendmsg
  5.24    0.002398          19       121           lseek
  4.55    0.002085          35        59           shutdown
  4.43    0.002029          34        59           accept4
  3.55    0.001625          13       118           recvfrom
  3.38    0.001546          13       118           getdents64
  1.38    0.000631          11        57           mmap
  1.29    0.000591           9        60           setsockopt
  0.96    0.000438           7        60           getpid
  0.69    0.000315          15        21           write
  0.25    0.000114           8        14           newfstatat
  0.22    0.000100           7        14           mprotect
  0.06    0.000026           8         3           getrandom
  0.05    0.000024           6         4           brk
  0.04    0.000019          19         1           socket
  0.04    0.000017          17         1         1 access
  0.03    0.000016          16         1         1 rt_sigreturn
  0.03    0.000015          15         1           bind
  0.03    0.000015           7         2           fcntl
  0.03    0.000014           4         3           rt_sigaction
  0.02    0.000009           9         1           listen
  0.01    0.000005           5         1           uname
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.045798          16      2757         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| sendmsg | 59 | 1.000 |
| fstat | 314 | 5.322 |
| accept4 | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| mprotect | 14 | 0.237 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| rt_sigreturn | 1 | 0.017 |
| brk | 4 | 0.068 |
| socket | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| bind | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| fcntl | 2 | 0.034 |
| uname | 1 | 0.017 |
| listen | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| rseq | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.49    0.008906          20       437           read
 12.85    0.006187          19       313           openat
 10.73    0.005167          29       178         1 pselect6
 10.63    0.005119          13       373           close
  9.88    0.004756          13       358           rt_sigprocmask
  6.54    0.003149          53        59           sendmsg
  5.90    0.002843           9       314           fstat
  4.87    0.002345          39        59           accept4
  4.81    0.002318          19       121           lseek
  4.65    0.002240          37        59           shutdown
  3.65    0.001758          14       118           getdents64
  3.42    0.001645          13       118           recvfrom
  1.58    0.000759          12        60           setsockopt
  0.97    0.000467           7        60           getpid
  0.35    0.000168           2        57           mmap
  0.29    0.000140          10        14           mprotect
  0.15    0.000074           3        21           write
  0.05    0.000022           1        14           newfstatat
  0.04    0.000017          17         1         1 rt_sigreturn
  0.03    0.000013           3         4           brk
  0.02    0.000010          10         1           socket
  0.02    0.000010           3         3           getrandom
  0.02    0.000008           8         1           bind
  0.01    0.000007           2         3           rt_sigaction
  0.01    0.000006           3         2           fcntl
  0.01    0.000005           5         1           uname
  0.01    0.000004           4         1           listen
  0.01    0.000003           3         1           set_robust_list
  0.01    0.000003           3         1           prlimit64
  0.01    0.000003           3         1           rseq
  0.00    0.000002           2         1           arch_prctl
  0.00    0.000002           2         1           set_tid_address
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.048156          17      2757         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| access | 0.017 | 0.017 | 0.017 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.068 | 0.068 | 0.068 |
| close | 6.322 | 6.322 | 6.322 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 0.034 | 0.034 | 0.034 |
| fstat | 5.322 | 5.322 | 5.322 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| getrandom | 0.051 | 0.051 | 0.051 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 2.051 | 2.051 | 2.051 |
| mmap | 0.966 | 0.966 | 0.966 |
| mprotect | 0.237 | 0.237 | 0.237 |
| newfstatat | 0.237 | 0.237 | 0.237 |
| openat | 5.305 | 5.305 | 5.305 |
| prlimit64 | 0.017 | 0.017 | 0.017 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 7.407 | 7.407 | 7.407 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rseq | 0.017 | 0.017 | 0.017 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.068 | 6.068 | 6.068 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.017 | 0.017 | 0.017 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 46.729 | 46.729 | 46.729 |
| uname | 0.017 | 0.017 | 0.017 |
| write | 0.356 | 0.356 | 0.356 |

#### microagent-http-push-http-pull — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 383 | 6.279 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| rt_sigprocmask | 246 | 4.033 |
| sendmsg | 61 | 1.000 |
| lseek | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| mmap | 57 | 0.934 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| newfstatat | 14 | 0.230 |
| mprotect | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| getrandom | 3 | 0.049 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.00    0.011313          25       449           read
 14.31    0.009523          29       322           openat
 10.10    0.006725          17       383           close
  9.88    0.006577         107        61        61 connect
  6.62    0.004409          21       207           write
  6.37    0.004237          13       322           fstat
  5.04    0.003356          13       246           rt_sigprocmask
  5.02    0.003340          54        61           sendmsg
  4.00    0.002663          21       123           lseek
  2.95    0.001964          16       122           getdents64
  2.94    0.001959          32        61           recvfrom
  2.69    0.001789          29        61           socket
  2.42    0.001614          28        57           mmap
  2.31    0.001539          25        61         1 pselect6
  2.12    0.001409          11       122           setsockopt
  1.39    0.000924          15        61           ppoll
  1.15    0.000768          12        61           getsockopt
  1.13    0.000750         750         1           execve
  0.93    0.000616          10        61           fcntl
  0.91    0.000606           9        62           getpid
  0.36    0.000239          17        14           newfstatat
  0.13    0.000085           6        14           mprotect
  0.07    0.000045          11         4           brk
  0.04    0.000025           8         3           rt_sigaction
  0.03    0.000023          23         1         1 access
  0.03    0.000018           6         3           getrandom
  0.02    0.000010          10         1           uname
  0.02    0.000010          10         1           arch_prctl
  0.02    0.000010          10         1           set_tid_address
  0.01    0.000009           9         1           set_robust_list
  0.01    0.000009           9         1           rseq
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.066564          22      2950        64 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| connect | 61 | 1.000 |
| close | 383 | 6.279 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 246 | 4.033 |
| lseek | 123 | 2.016 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| mmap | 57 | 0.934 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| access | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 16.14    0.009776          21       449           read
 13.41    0.008122          25       322           openat
 10.35    0.006270         102        61        61 connect
 10.01    0.006064          15       383           close
  7.50    0.004546          21       207           write
  5.74    0.003479          10       322           fstat
  5.62    0.003404          55        61           sendmsg
  5.18    0.003135          12       246           rt_sigprocmask
  4.27    0.002585          21       123           lseek
  3.55    0.002150          35        61           recvfrom
  2.86    0.001735          14       122           getdents64
  2.80    0.001696          27        61           socket
  2.46    0.001489          24        61         1 pselect6
  2.21    0.001338          10       122           setsockopt
  1.49    0.000901          15        57           mmap
  1.40    0.000847          13        61           ppoll
  1.19    0.000723          11        61           getsockopt
  1.04    0.000631         631         1           execve
  0.99    0.000597           9        61           fcntl
  0.77    0.000466           7        62           getpid
  0.36    0.000217          15        14           mprotect
  0.27    0.000166          11        14           newfstatat
  0.13    0.000080          20         4           brk
  0.09    0.000055          18         3           rt_sigaction
  0.05    0.000028           9         3           getrandom
  0.04    0.000027          27         1         1 rt_sigreturn
  0.03    0.000019          19         1           prlimit64
  0.02    0.000015          15         1         1 access
  0.02    0.000013          13         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
  0.00    0.000000           0         1           set_robust_list
  0.00    0.000000           0         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.060574          20      2950        64 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 383 | 6.279 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 246 | 4.033 |
| lseek | 123 | 2.016 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| mmap | 57 | 0.934 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rseq | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 16.60    0.010841          24       449           read
 13.69    0.008938          27       322           openat
 10.03    0.006546          17       383           close
  9.68    0.006323         103        61        61 connect
  7.32    0.004782          23       207           write
  5.92    0.003866          12       322           fstat
  5.23    0.003418          56        61           sendmsg
  4.71    0.003076          12       246           rt_sigprocmask
  4.29    0.002802          22       123           lseek
  3.28    0.002140          35        61           recvfrom
  3.11    0.002033          16       122           getdents64
  2.65    0.001729          28        61           socket
  2.56    0.001671          27        61         1 pselect6
  2.45    0.001602          28        57           mmap
  2.02    0.001319          10       122           setsockopt
  1.33    0.000867          14        61           ppoll
  1.12    0.000732          12        61           getsockopt
  0.94    0.000615          10        61           fcntl
  0.94    0.000611         611         1           execve
  0.88    0.000572           9        62           getpid
  0.40    0.000262          18        14           mprotect
  0.39    0.000255          18        14           newfstatat
  0.14    0.000094          23         4           brk
  0.08    0.000052          17         3           rt_sigaction
  0.06    0.000038          12         3           getrandom
  0.05    0.000035          35         1         1 rt_sigreturn
  0.02    0.000015          15         1         1 access
  0.02    0.000015          15         1           uname
  0.02    0.000011          11         1           arch_prctl
  0.01    0.000009           9         1           set_tid_address
  0.01    0.000009           9         1           set_robust_list
  0.01    0.000009           9         1           rseq
  0.01    0.000008           8         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.065295          22      2950        64 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.066 | 0.066 | 0.066 |
| close | 6.279 | 6.279 | 6.279 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.000 | 1.000 | 1.000 |
| fstat | 5.279 | 5.279 | 5.279 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.049 | 0.049 | 0.049 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 2.016 | 2.016 | 2.016 |
| mmap | 0.934 | 0.934 | 0.934 |
| mprotect | 0.230 | 0.230 | 0.230 |
| newfstatat | 0.230 | 0.230 | 0.230 |
| openat | 5.279 | 5.279 | 5.279 |
| ppoll | 1.000 | 1.000 | 1.000 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.361 | 7.361 | 7.361 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.033 | 4.033 | 4.033 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 48.361 | 48.361 | 48.361 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 3.393 | 3.393 | 3.393 |

#### microagent-http-push-http-pull — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| write | 21 | 0.356 |
| mmap | 57 | 0.966 |
| mprotect | 14 | 0.237 |
| rt_sigreturn | 1 | 0.017 |
| newfstatat | 14 | 0.237 |
| bind | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| rseq | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| brk | 4 | 0.068 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.24    0.008481          19       437           read
 12.76    0.005933          18       313           openat
 11.33    0.005268          29       178         1 pselect6
 10.82    0.005032          13       373           close
  9.45    0.004395          12       358           rt_sigprocmask
  6.29    0.002923           9       314           fstat
  5.86    0.002723          46        59           sendmsg
  5.18    0.002407          19       121           lseek
  4.56    0.002120          35        59           accept4
  4.18    0.001943          32        59           shutdown
  3.81    0.001771          15       118           getdents64
  3.60    0.001672          14       118           recvfrom
  1.54    0.000716          11        60           setsockopt
  1.07    0.000498           8        60           getpid
  0.48    0.000224          10        21           write
  0.43    0.000201           3        57           mmap
  0.11    0.000049           3        14           mprotect
  0.07    0.000032          32         1         1 rt_sigreturn
  0.05    0.000023           1        14           newfstatat
  0.03    0.000015          15         1           bind
  0.03    0.000014           4         3           rt_sigaction
  0.03    0.000012          12         1           socket
  0.02    0.000011           5         2           fcntl
  0.02    0.000007           7         1           listen
  0.01    0.000004           4         1           uname
  0.01    0.000004           1         3           getrandom
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.00    0.000000           0         4           brk
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.046491          16      2757         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| mmap | 57 | 0.966 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| execve | 1 | 0.017 |
| write | 21 | 0.356 |
| mprotect | 14 | 0.237 |
| newfstatat | 14 | 0.237 |
| rt_sigreturn | 1 | 0.017 |
| brk | 4 | 0.068 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| bind | 1 | 0.017 |
| access | 1 | 0.017 |
| uname | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| arch_prctl | 1 | 0.017 |
| rseq | 1 | 0.017 |
| listen | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.22    0.009208          21       437           read
 12.85    0.006495          20       313           openat
 10.73    0.005420          30       178         1 pselect6
 10.45    0.005279          14       373           close
  9.45    0.004776          13       358           rt_sigprocmask
  6.32    0.003195          10       314           fstat
  5.51    0.002786          47        59           sendmsg
  5.04    0.002545          21       121           lseek
  4.40    0.002223          37        59           shutdown
  4.38    0.002213          37        59           accept4
  3.62    0.001831          15       118           getdents64
  3.41    0.001725          14       118           recvfrom
  1.41    0.000715          12        57           mmap
  1.31    0.000664          11        60           setsockopt
  1.01    0.000510           8        60           getpid
  0.65    0.000329         329         1           execve
  0.35    0.000176           8        21           write
  0.31    0.000156          11        14           mprotect
  0.21    0.000107           7        14           newfstatat
  0.07    0.000037          37         1         1 rt_sigreturn
  0.06    0.000030           7         4           brk
  0.04    0.000019           6         3           rt_sigaction
  0.03    0.000013          13         1           socket
  0.03    0.000013          13         1           set_robust_list
  0.03    0.000013           4         3           getrandom
  0.02    0.000011          11         1           bind
  0.01    0.000007           7         1         1 access
  0.01    0.000007           7         1           uname
  0.01    0.000007           3         2           fcntl
  0.01    0.000006           6         1           arch_prctl
  0.01    0.000006           6         1           rseq
  0.01    0.000005           5         1           listen
  0.01    0.000005           5         1           set_tid_address
  0.01    0.000003           3         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.050535          18      2757         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| close | 373 | 6.322 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| lseek | 121 | 2.051 |
| sendmsg | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| mmap | 57 | 0.966 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mprotect | 14 | 0.237 |
| newfstatat | 14 | 0.237 |
| write | 21 | 0.356 |
| brk | 4 | 0.068 |
| getrandom | 3 | 0.051 |
| rt_sigaction | 3 | 0.051 |
| access | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| rseq | 1 | 0.017 |
| uname | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.08    0.008251          18       437           read
 13.83    0.005983          19       313           openat
 10.85    0.004694          12       373           close
 10.01    0.004328          24       178         1 pselect6
  9.41    0.004068          11       358           rt_sigprocmask
  6.57    0.002841           9       314           fstat
  4.98    0.002154          17       121           lseek
  4.89    0.002113          35        59           sendmsg
  4.41    0.001907          32        59           shutdown
  4.14    0.001791          30        59           accept4
  3.59    0.001553          13       118           getdents64
  3.33    0.001439          12       118           recvfrom
  1.81    0.000781          13        57           mmap
  1.20    0.000521           8        60           setsockopt
  0.97    0.000418           6        60           getpid
  0.39    0.000167          11        14           mprotect
  0.22    0.000095           6        14           newfstatat
  0.14    0.000061           2        21           write
  0.07    0.000031           7         4           brk
  0.03    0.000015           5         3           getrandom
  0.03    0.000011           3         3           rt_sigaction
  0.02    0.000007           7         1         1 access
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000004           4         1           prlimit64
  0.01    0.000004           4         1           rseq
  0.01    0.000003           3         1           uname
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         2           fcntl
------ ----------- ----------- --------- --------- ----------------
100.00    0.043250          15      2757         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| access | 0.017 | 0.017 | 0.017 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.068 | 0.068 | 0.068 |
| close | 6.322 | 6.322 | 6.322 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 0.034 | 0.034 | 0.034 |
| fstat | 5.322 | 5.322 | 5.322 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| getrandom | 0.051 | 0.051 | 0.051 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 2.051 | 2.051 | 2.051 |
| mmap | 0.966 | 0.966 | 0.966 |
| mprotect | 0.237 | 0.237 | 0.237 |
| newfstatat | 0.237 | 0.237 | 0.237 |
| openat | 5.305 | 5.305 | 5.305 |
| prlimit64 | 0.017 | 0.017 | 0.017 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 7.407 | 7.407 | 7.407 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rseq | 0.017 | 0.017 | 0.017 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.068 | 6.068 | 6.068 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.017 | 0.017 | 0.017 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 46.729 | 46.729 | 46.729 |
| uname | 0.017 | 0.017 | 0.017 |
| write | 0.356 | 0.356 | 0.356 |

#### microagent-full — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 124 | 2.033 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| mmap | 57 | 0.934 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| fcntl | 3 | 0.049 |
| prlimit64 | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| rseq | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 28.82    0.011412          25       449           read
 22.50    0.008911          27       322           openat
 11.70    0.004633          14       322           close
 10.36    0.004103          12       322           fstat
  7.56    0.002993          24       123           lseek
  4.81    0.001904          15       122           getdents64
  4.49    0.001780          14       124           rt_sigprocmask
  4.19    0.001659          27        61         1 pselect6
  2.36    0.000936          11        82           write
  1.33    0.000526           8        62           getpid
  1.11    0.000441           7        57           mmap
  0.45    0.000180          12        14           mprotect
  0.13    0.000050           3        14           newfstatat
  0.05    0.000019           4         4           brk
  0.05    0.000019           6         3           rt_sigaction
  0.03    0.000012           4         3           getrandom
  0.01    0.000005           1         3           fcntl
  0.01    0.000005           5         1           prlimit64
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000003           3         1           uname
  0.01    0.000003           3         1           set_robust_list
  0.01    0.000002           2         1           set_tid_address
  0.01    0.000002           2         1           rseq
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.039602          18      2096         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 124 | 2.033 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| mmap | 57 | 0.934 |
| getpid | 62 | 1.016 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| fcntl | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| brk | 4 | 0.066 |
| prlimit64 | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| rseq | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| set_robust_list | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| uname | 1 | 0.016 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 25.77    0.009745          21       449           read
 21.52    0.008139          25       322           openat
 11.99    0.004532          14       322           close
  9.21    0.003483          10       322           fstat
  7.81    0.002955          24       123           lseek
  5.13    0.001938          15       122           getdents64
  4.64    0.001755          14       124           rt_sigprocmask
  4.28    0.001618          26        61         1 pselect6
  3.33    0.001260          15        82           write
  2.85    0.001077          18        57           mmap
  1.31    0.000494           7        62           getpid
  1.17    0.000442          31        14           mprotect
  0.36    0.000135           9        14           newfstatat
  0.11    0.000042          14         3           fcntl
  0.11    0.000041          13         3           getrandom
  0.10    0.000038          38         1         1 rt_sigreturn
  0.05    0.000020           5         4           brk
  0.05    0.000018          18         1           prlimit64
  0.04    0.000017          17         1           arch_prctl
  0.04    0.000016          16         1           rseq
  0.04    0.000015           5         3           rt_sigaction
  0.04    0.000014          14         1           set_robust_list
  0.03    0.000013          13         1           set_tid_address
  0.02    0.000006           6         1           uname
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.037813          18      2096         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 322 | 5.279 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| rt_sigprocmask | 124 | 2.033 |
| getdents64 | 122 | 2.000 |
| mmap | 57 | 0.934 |
| pselect6 | 61 | 1.000 |
| write | 82 | 1.344 |
| getpid | 62 | 1.016 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigreturn | 1 | 0.016 |
| getrandom | 3 | 0.049 |
| fcntl | 3 | 0.049 |
| prlimit64 | 1 | 0.016 |
| rseq | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| total | 2096 | 34.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 26.06    0.009864          21       449           read
 22.41    0.008482          26       322           openat
 11.17    0.004228          13       322           close
  9.61    0.003638          11       322           fstat
  7.11    0.002692          21       123           lseek
  5.00    0.001892          15       124           rt_sigprocmask
  4.91    0.001859          15       122           getdents64
  4.13    0.001565          27        57           mmap
  3.84    0.001455          23        61         1 pselect6
  2.68    0.001016          12        82           write
  1.33    0.000505           8        62           getpid
  0.72    0.000273          19        14           mprotect
  0.69    0.000263          18        14           newfstatat
  0.08    0.000032           8         4           brk
  0.07    0.000027          27         1         1 rt_sigreturn
  0.05    0.000020           6         3           getrandom
  0.03    0.000011           3         3           fcntl
  0.02    0.000009           9         1           prlimit64
  0.02    0.000007           7         1           rseq
  0.02    0.000006           6         1           arch_prctl
  0.02    0.000006           6         1           set_tid_address
  0.01    0.000005           5         1           set_robust_list
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.037855          18      2096         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.066 | 0.066 | 0.066 |
| close | 5.279 | 5.279 | 5.279 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 0.049 | 0.049 | 0.049 |
| fstat | 5.279 | 5.279 | 5.279 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.049 | 0.049 | 0.049 |
| lseek | 2.016 | 2.016 | 2.016 |
| mmap | 0.934 | 0.934 | 0.934 |
| mprotect | 0.230 | 0.230 | 0.230 |
| newfstatat | 0.230 | 0.230 | 0.230 |
| openat | 5.279 | 5.279 | 5.279 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.361 | 7.361 | 7.361 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.033 | 2.033 | 2.033 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 34.361 | 34.361 | 34.361 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.344 | 1.344 | 1.344 |

#### microagent-full — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 383 | 6.279 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| lseek | 123 | 2.016 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 246 | 4.033 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| mmap | 57 | 0.934 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| mprotect | 14 | 0.230 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| rt_sigaction | 3 | 0.049 |
| getrandom | 3 | 0.049 |
| rseq | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| access | 1 | 0.016 |
| execve | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.96    0.011943          26       449           read
 14.40    0.009579          29       322           openat
 10.45    0.006952          18       383           close
  9.75    0.006486         106        61        61 connect
  6.64    0.004414          21       207           write
  6.43    0.004276          13       322           fstat
  5.03    0.003343          27       123           lseek
  4.78    0.003179          52        61           sendmsg
  4.61    0.003064          12       246           rt_sigprocmask
  2.99    0.001991          16       122           getdents64
  2.91    0.001938          31        61           recvfrom
  2.62    0.001742          28        61           socket
  2.32    0.001545          25        61         1 pselect6
  1.98    0.001317          10       122           setsockopt
  1.86    0.001239          21        57           mmap
  1.30    0.000867          14        61           ppoll
  1.13    0.000750          12        61           getsockopt
  0.97    0.000647          10        61           fcntl
  0.83    0.000549           8        62           getpid
  0.38    0.000252          18        14           mprotect
  0.29    0.000191          13        14           newfstatat
  0.09    0.000060          15         4           brk
  0.06    0.000042          14         3           rt_sigaction
  0.06    0.000037          12         3           getrandom
  0.04    0.000028          28         1           rseq
  0.03    0.000017          17         1         1 rt_sigreturn
  0.02    0.000016          16         1           prlimit64
  0.02    0.000015          15         1           uname
  0.02    0.000011          11         1           arch_prctl
  0.02    0.000010          10         1           set_tid_address
  0.01    0.000009           9         1           set_robust_list
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.066509          22      2950        64 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 383 | 6.279 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 246 | 4.033 |
| lseek | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| mmap | 57 | 0.934 |
| fcntl | 61 | 1.000 |
| getpid | 62 | 1.016 |
| newfstatat | 14 | 0.230 |
| mprotect | 14 | 0.230 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| brk | 4 | 0.066 |
| set_tid_address | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| getrandom | 3 | 0.049 |
| rseq | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| prlimit64 | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.26    0.010205          22       449           read
 14.24    0.008418          26       322           openat
 10.79    0.006380          16       383           close
 10.39    0.006140         100        61        61 connect
  6.54    0.003867          18       207           write
  6.37    0.003765          11       322           fstat
  5.12    0.003027          49        61           sendmsg
  4.88    0.002882          11       246           rt_sigprocmask
  4.57    0.002703          21       123           lseek
  3.32    0.001964          16       122           getdents64
  3.15    0.001864          30        61           recvfrom
  2.86    0.001691          27        61           socket
  2.62    0.001550          25        61         1 pselect6
  2.06    0.001219           9       122           setsockopt
  1.50    0.000889          14        61           ppoll
  1.24    0.000731          11        61           getsockopt
  0.98    0.000581          10        57           mmap
  0.93    0.000548           8        61           fcntl
  0.87    0.000512           8        62           getpid
  0.12    0.000069           4        14           newfstatat
  0.10    0.000057           4        14           mprotect
  0.05    0.000027          27         1         1 rt_sigreturn
  0.01    0.000005           5         1         1 access
  0.01    0.000004           4         1           arch_prctl
  0.01    0.000003           0         4           brk
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.01    0.000003           1         3           getrandom
  0.01    0.000003           3         1           rseq
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           prlimit64
------ ----------- ----------- --------- --------- ----------------
100.00    0.059113          20      2950        64 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 449 | 7.361 |
| openat | 322 | 5.279 |
| close | 383 | 6.279 |
| connect | 61 | 1.000 |
| write | 207 | 3.393 |
| fstat | 322 | 5.279 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 246 | 4.033 |
| lseek | 123 | 2.016 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| mmap | 57 | 0.934 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| fcntl | 61 | 1.000 |
| execve | 1 | 0.016 |
| mprotect | 14 | 0.230 |
| getpid | 62 | 1.016 |
| newfstatat | 14 | 0.230 |
| brk | 4 | 0.066 |
| getrandom | 3 | 0.049 |
| rt_sigaction | 3 | 0.049 |
| prlimit64 | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| access | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_robust_list | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| rseq | 1 | 0.016 |
| total | 2950 | 48.361 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 15.76    0.009640          21       449           read
 13.61    0.008327          25       322           openat
 10.19    0.006231          16       383           close
  9.92    0.006065          99        61        61 connect
  7.12    0.004352          21       207           write
  5.84    0.003575          11       322           fstat
  5.62    0.003437          56        61           sendmsg
  5.14    0.003143          12       246           rt_sigprocmask
  4.26    0.002606          21       123           lseek
  3.43    0.002100          34        61           recvfrom
  2.70    0.001653          27        61           socket
  2.69    0.001643          13       122           getdents64
  2.31    0.001415          23        61         1 pselect6
  2.28    0.001393          24        57           mmap
  2.15    0.001314          10       122           setsockopt
  1.38    0.000845          13        61           ppoll
  1.16    0.000707          11        61           getsockopt
  1.04    0.000638          10        61           fcntl
  1.03    0.000628         628         1           execve
  0.85    0.000517          36        14           mprotect
  0.80    0.000492           7        62           getpid
  0.38    0.000230          16        14           newfstatat
  0.11    0.000066          16         4           brk
  0.07    0.000045          15         3           getrandom
  0.04    0.000027           9         3           rt_sigaction
  0.03    0.000017          17         1           prlimit64
  0.02    0.000012          12         1         1 rt_sigreturn
  0.02    0.000010          10         1         1 access
  0.01    0.000009           9         1           uname
  0.01    0.000008           8         1           set_robust_list
  0.01    0.000007           7         1           arch_prctl
  0.01    0.000007           7         1           set_tid_address
  0.01    0.000007           7         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.061166          20      2950        64 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| access | 0.016 | 0.016 | 0.016 |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.066 | 0.066 | 0.066 |
| close | 6.279 | 6.279 | 6.279 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.000 | 1.000 | 1.000 |
| fstat | 5.279 | 5.279 | 5.279 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getrandom | 0.049 | 0.049 | 0.049 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 2.016 | 2.016 | 2.016 |
| mmap | 0.934 | 0.934 | 0.934 |
| mprotect | 0.230 | 0.230 | 0.230 |
| newfstatat | 0.230 | 0.230 | 0.230 |
| openat | 5.279 | 5.279 | 5.279 |
| ppoll | 1.000 | 1.000 | 1.000 |
| prlimit64 | 0.016 | 0.016 | 0.016 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 7.361 | 7.361 | 7.361 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rseq | 0.016 | 0.016 | 0.016 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.033 | 4.033 | 4.033 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 48.361 | 48.361 | 48.361 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 3.393 | 3.393 | 3.393 |

#### microagent-full — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| close | 373 | 6.322 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| lseek | 121 | 2.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| mmap | 57 | 0.966 |
| getpid | 60 | 1.017 |
| mprotect | 14 | 0.237 |
| write | 21 | 0.356 |
| newfstatat | 14 | 0.237 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| brk | 4 | 0.068 |
| access | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| prlimit64 | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| listen | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| rseq | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.96    0.008328          19       437           read
 13.70    0.006021          19       313           openat
 10.56    0.004641          12       373           close
 10.35    0.004549          25       178         1 pselect6
  9.63    0.004229          11       358           rt_sigprocmask
  6.36    0.002795           8       314           fstat
  5.31    0.002332          19       121           lseek
  5.21    0.002289          38        59           sendmsg
  4.25    0.001867          31        59           accept4
  3.98    0.001747          29        59           shutdown
  3.70    0.001624          13       118           getdents64
  3.54    0.001554          13       118           recvfrom
  1.47    0.000647          10        60           setsockopt
  1.12    0.000490           8        57           mmap
  1.01    0.000445           7        60           getpid
  0.38    0.000166          11        14           mprotect
  0.21    0.000094           4        21           write
  0.13    0.000057           4        14           newfstatat
  0.02    0.000010          10         1         1 rt_sigreturn
  0.02    0.000007           7         1           socket
  0.01    0.000006           6         1           bind
  0.01    0.000004           1         4           brk
  0.01    0.000004           4         1         1 access
  0.01    0.000004           2         2           fcntl
  0.01    0.000004           4         1           prlimit64
  0.01    0.000004           1         3           getrandom
  0.01    0.000003           3         1           listen
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           set_robust_list
  0.01    0.000003           3         1           rseq
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.043933          15      2757         3 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| pselect6 | 178 | 3.017 |
| close | 373 | 6.322 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| mmap | 57 | 0.966 |
| write | 21 | 0.356 |
| mprotect | 14 | 0.237 |
| rt_sigreturn | 1 | 0.017 |
| newfstatat | 14 | 0.237 |
| rt_sigaction | 3 | 0.051 |
| brk | 4 | 0.068 |
| getrandom | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| fcntl | 2 | 0.034 |
| set_tid_address | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_robust_list | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| rseq | 1 | 0.017 |
| access | 1 | 0.017 |
| execve | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.49    0.009455          21       437           read
 13.28    0.006792          21       313           openat
 10.90    0.005574          31       178         1 pselect6
 10.90    0.005572          14       373           close
  9.34    0.004775          13       358           rt_sigprocmask
  6.31    0.003225          10       314           fstat
  5.80    0.002964          50        59           sendmsg
  5.31    0.002717          22       121           lseek
  4.42    0.002262          38        59           shutdown
  4.36    0.002229          37        59           accept4
  3.72    0.001904          16       118           getdents64
  3.53    0.001805          15       118           recvfrom
  1.48    0.000756          12        60           setsockopt
  1.04    0.000531           8        60           getpid
  0.43    0.000220           3        57           mmap
  0.24    0.000124           5        21           write
  0.21    0.000109           7        14           mprotect
  0.06    0.000032          32         1         1 rt_sigreturn
  0.06    0.000029           2        14           newfstatat
  0.02    0.000012           4         3           rt_sigaction
  0.02    0.000011           2         4           brk
  0.01    0.000007           2         3           getrandom
  0.01    0.000006           6         1           socket
  0.01    0.000005           5         1           bind
  0.01    0.000003           3         1           listen
  0.01    0.000003           1         2           fcntl
  0.01    0.000003           3         1           set_tid_address
  0.00    0.000002           2         1           uname
  0.00    0.000002           2         1           arch_prctl
  0.00    0.000002           2         1           set_robust_list
  0.00    0.000002           2         1           prlimit64
  0.00    0.000002           2         1           rseq
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
------ ----------- ----------- --------- --------- ----------------
100.00    0.051135          18      2757         3 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| read | 437 | 7.407 |
| openat | 313 | 5.305 |
| close | 373 | 6.322 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 358 | 6.068 |
| fstat | 314 | 5.322 |
| sendmsg | 59 | 1.000 |
| lseek | 121 | 2.051 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| mmap | 57 | 0.966 |
| getpid | 60 | 1.017 |
| execve | 1 | 0.017 |
| write | 21 | 0.356 |
| mprotect | 14 | 0.237 |
| newfstatat | 14 | 0.237 |
| set_robust_list | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| getrandom | 3 | 0.051 |
| socket | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| bind | 1 | 0.017 |
| access | 1 | 0.017 |
| rseq | 1 | 0.017 |
| brk | 4 | 0.068 |
| fcntl | 2 | 0.034 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| prlimit64 | 1 | 0.017 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| total | 2757 | 46.729 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.63    0.008010          18       437           read
 13.06    0.005614          17       313           openat
 10.82    0.004654          12       373           close
 10.49    0.004511          25       178         1 pselect6
  8.75    0.003761          10       358           rt_sigprocmask
  6.31    0.002714           8       314           fstat
  5.67    0.002439          41        59           sendmsg
  5.45    0.002344          19       121           lseek
  4.31    0.001853          31        59           shutdown
  4.28    0.001842          31        59           accept4
  3.85    0.001655          14       118           getdents64
  3.22    0.001386          11       118           recvfrom
  1.47    0.000631          10        60           setsockopt
  1.22    0.000526           9        57           mmap
  1.07    0.000462           7        60           getpid
  0.46    0.000197         197         1           execve
  0.29    0.000123           5        21           write
  0.27    0.000118           8        14           mprotect
  0.17    0.000071           5        14           newfstatat
  0.04    0.000019          19         1           set_robust_list
  0.04    0.000017          17         1         1 rt_sigreturn
  0.02    0.000009           3         3           getrandom
  0.02    0.000007           7         1           socket
  0.01    0.000006           2         3           rt_sigaction
  0.01    0.000005           5         1           bind
  0.01    0.000004           4         1         1 access
  0.01    0.000004           4         1           rseq
  0.01    0.000003           0         4           brk
  0.01    0.000003           1         2           fcntl
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
  0.01    0.000003           3         1           prlimit64
  0.00    0.000002           2         1           listen
  0.00    0.000002           2         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.043001          15      2757         3 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| access | 0.017 | 0.017 | 0.017 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.068 | 0.068 | 0.068 |
| close | 6.322 | 6.322 | 6.322 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 0.034 | 0.034 | 0.034 |
| fstat | 5.322 | 5.322 | 5.322 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| getrandom | 0.051 | 0.051 | 0.051 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 2.051 | 2.051 | 2.051 |
| mmap | 0.966 | 0.966 | 0.966 |
| mprotect | 0.237 | 0.237 | 0.237 |
| newfstatat | 0.237 | 0.237 | 0.237 |
| openat | 5.305 | 5.305 | 5.305 |
| prlimit64 | 0.017 | 0.017 | 0.017 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 7.407 | 7.407 | 7.407 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rseq | 0.017 | 0.017 | 0.017 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.068 | 6.068 | 6.068 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_robust_list | 0.017 | 0.017 | 0.017 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 46.729 | 46.729 | 46.729 |
| uname | 0.017 | 0.017 | 0.017 |
| write | 0.356 | 0.356 | 0.356 |

#### microagent-stdout-static — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| munmap | 161 | 2.639 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| execve | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.36    0.008319          27       308           open
 13.48    0.005507          22       250           readv
 11.71    0.004786          26       183           read
 11.71    0.004786          29       161           munmap
 10.21    0.004170          13       308           close
  8.68    0.003547          21       163           mmap
  5.03    0.002057          33        61           lseek
  4.47    0.001827          14       123           rt_sigprocmask
  4.45    0.001817          14       122           getdents64
  3.98    0.001626          26        61         1 pselect6
  1.99    0.000812          13        61           write
  1.54    0.000631           9        64           fcntl
  1.28    0.000524           8        62           getpid
  0.53    0.000215          10        21           writev
  0.43    0.000176         176         1           execve
  0.08    0.000032          32         1         1 rt_sigreturn
  0.02    0.000009           3         3           rt_sigaction
  0.02    0.000008           4         2           brk
  0.01    0.000003           3         1           uname
  0.01    0.000003           3         1           arch_prctl
  0.01    0.000003           3         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.040858          20      1958         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| munmap | 161 | 2.639 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| mmap | 163 | 2.672 |
| close | 308 | 5.049 |
| getdents64 | 122 | 2.000 |
| lseek | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| uname | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.01    0.003025           9       308           open
 13.43    0.002256          14       161           munmap
 13.21    0.002219           8       250           readv
 10.67    0.001793           9       183           read
  9.87    0.001658          10       163           mmap
  9.42    0.001582           5       308           close
  4.95    0.000831           6       122           getdents64
  4.66    0.000783          12        61           lseek
  4.52    0.000760          12        61         1 pselect6
  3.65    0.000614           4       123           rt_sigprocmask
  2.42    0.000407           6        61           write
  1.53    0.000257           4        64           fcntl
  1.32    0.000222         222         1           execve
  1.17    0.000197           3        62           getpid
  0.93    0.000157           7        21           writev
  0.07    0.000012           4         3           rt_sigaction
  0.07    0.000011           5         2           brk
  0.03    0.000005           5         1           uname
  0.02    0.000004           4         1         1 rt_sigreturn
  0.02    0.000004           4         1           arch_prctl
  0.02    0.000003           3         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.016800           8      1958         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| munmap | 161 | 2.639 |
| mmap | 163 | 2.672 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.16    0.002368           7       308           open
 14.73    0.001730           6       250           readv
 11.21    0.001317           7       183           read
 10.67    0.001253           4       308           close
 10.67    0.001253           7       161           munmap
  7.42    0.000872           5       163           mmap
  5.46    0.000641           5       122           getdents64
  5.06    0.000594           9        61         1 pselect6
  4.95    0.000582           9        61           lseek
  4.23    0.000497           4       123           rt_sigprocmask
  2.18    0.000256           4        61           write
  1.63    0.000191           2        64           fcntl
  1.38    0.000162           2        62           getpid
  0.22    0.000026           1        21           writev
  0.03    0.000004           4         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.011746           5      1958         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 5.049 | 5.049 | 5.049 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.049 | 1.049 | 1.049 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.016 | 2.016 | 2.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.098 | 32.098 | 32.098 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.000 | 1.000 | 1.000 |
| writev | 0.344 | 0.344 | 0.344 |

#### microagent-http-push-static — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| connect | 61 | 1.000 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 12.49    0.007130          23       308           open
 10.09    0.005761          15       369           close
  9.00    0.005139          20       250           readv
  8.99    0.005133          84        61        61 connect
  8.72    0.004979          30       161           munmap
  7.73    0.004410          24       183           read
  6.71    0.003829          18       207           writev
  5.28    0.003015          18       163           mmap
  4.89    0.002791          45        61           sendmsg
  4.52    0.002577          10       245           rt_sigprocmask
  3.45    0.001970          32        61           lseek
  3.18    0.001816          29        61           recvfrom
  2.93    0.001672          13       122           getdents64
  2.46    0.001404          23        61           socket
  2.23    0.001271          20        61         1 pselect6
  2.18    0.001242          10       122           setsockopt
  1.77    0.001009           8       122           fcntl
  1.34    0.000766          12        61           ppoll
  1.17    0.000669          10        61           getsockopt
  0.83    0.000475           7        62           getpid
  0.03    0.000018          18         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.057076          20      2812        63 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| connect | 61 | 1.000 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.29    0.008066          26       308           open
  9.40    0.005706          15       369           close
  9.24    0.005607          91        61        61 connect
  9.22    0.005599          22       250           readv
  7.83    0.004755          29       161           munmap
  7.25    0.004400          24       183           read
  7.15    0.004341          20       207           writev
  5.68    0.003450          21       163           mmap
  4.90    0.002974          48        61           sendmsg
  4.76    0.002891          11       245           rt_sigprocmask
  3.14    0.001908          31        61           lseek
  2.87    0.001739          28        61           recvfrom
  2.75    0.001672          13       122           getdents64
  2.27    0.001379          22        61           socket
  2.03    0.001233          10       122           setsockopt
  1.97    0.001194          19        61         1 pselect6
  1.77    0.001072           8       122           fcntl
  1.37    0.000834          13        61           ppoll
  1.19    0.000721          11        61           getsockopt
  0.92    0.000558         558         1           execve
  0.77    0.000466           7        62           getpid
  0.06    0.000035          17         2           brk
  0.05    0.000029           9         3           rt_sigaction
  0.04    0.000023          23         1         1 rt_sigreturn
  0.03    0.000021          21         1           arch_prctl
  0.02    0.000011          11         1           uname
  0.02    0.000010          10         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.060694          21      2812        63 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| connect | 61 | 1.000 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.21    0.008672          28       308           open
  9.43    0.006193          16       369           close
  9.05    0.005940          97        61        61 connect
  8.96    0.005886          23       250           readv
  8.73    0.005734          35       161           munmap
  7.36    0.004834          26       183           read
  6.82    0.004479          21       207           writev
  6.05    0.003971          24       163           mmap
  4.89    0.003208          52        61           sendmsg
  4.48    0.002941          12       245           rt_sigprocmask
  3.29    0.002159          35        61           lseek
  3.07    0.002016          16       122           getdents64
  2.72    0.001783          29        61           recvfrom
  2.45    0.001607          26        61           socket
  2.05    0.001348          22        61         1 pselect6
  1.78    0.001168           9       122           setsockopt
  1.76    0.001153           9       122           fcntl
  1.25    0.000819          13        61           ppoll
  1.00    0.000654          10        61           getsockopt
  0.80    0.000528           8        62           getpid
  0.69    0.000455         455         1           execve
  0.06    0.000037          37         1         1 rt_sigreturn
  0.05    0.000031          10         3           rt_sigaction
  0.04    0.000028          14         2           brk
  0.02    0.000011          11         1           uname
  0.01    0.000007           7         1           arch_prctl
  0.01    0.000005           5         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.065667          23      2812        63 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 6.049 | 6.049 | 6.049 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 2.000 | 2.000 | 2.000 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| ppoll | 1.000 | 1.000 | 1.000 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.016 | 4.016 | 4.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.098 | 46.098 | 46.098 |
| uname | 0.016 | 0.016 | 0.016 |
| writev | 3.393 | 3.393 | 3.393 |

#### microagent-http-pull-static — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| read | 177 | 3.000 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| shutdown | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| execve | 1 | 0.017 |
| writev | 21 | 0.356 |
| rt_sigaction | 3 | 0.051 |
| brk | 2 | 0.034 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.06    0.010567          31       338           munmap
 12.26    0.007595          22       340           mmap
 10.62    0.006578          22       298           open
  8.16    0.005053          14       358           close
  7.79    0.004828          19       242           readv
  7.29    0.004519          25       177           read
  6.97    0.004320          24       178         1 pselect6
  6.94    0.004300          12       357           rt_sigprocmask
  4.30    0.002664          45        59           sendmsg
  3.36    0.002083          35        59           accept4
  3.11    0.001925          32        59           lseek
  2.99    0.001854          15       118           getdents64
  2.98    0.001847          31        59           shutdown
  2.55    0.001579          13       118           recvfrom
  1.00    0.000620          10        60           setsockopt
  0.90    0.000557           9        61           fcntl
  0.84    0.000519           8        60           getpid
  0.38    0.000235         235         1           execve
  0.37    0.000228          10        21           writev
  0.02    0.000015           5         3           rt_sigaction
  0.02    0.000014           7         2           brk
  0.02    0.000013          13         1           socket
  0.02    0.000010          10         1           bind
  0.01    0.000006           6         1           listen
  0.01    0.000006           6         1           uname
  0.01    0.000006           6         1           arch_prctl
  0.01    0.000006           6         1           set_tid_address
  0.00    0.000000           0         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.061947          20      2975         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| pselect6 | 178 | 3.017 |
| readv | 242 | 4.102 |
| read | 177 | 3.000 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.15    0.010255          30       338           munmap
 12.14    0.007261          21       340           mmap
  9.96    0.005958          19       298           open
  8.31    0.004968          13       358           close
  7.67    0.004584          25       178         1 pselect6
  7.56    0.004523          18       242           readv
  7.08    0.004235          23       177           read
  7.02    0.004198          11       357           rt_sigprocmask
  4.31    0.002575          43        59           sendmsg
  3.66    0.002186          37        59           accept4
  3.43    0.002051          34        59           shutdown
  3.24    0.001935          32        59           lseek
  2.95    0.001765          14       118           getdents64
  2.59    0.001550          13       118           recvfrom
  1.13    0.000674          11        60           setsockopt
  0.88    0.000525           8        61           fcntl
  0.75    0.000451           7        60           getpid
  0.13    0.000077           3        21           writev
  0.05    0.000028          28         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.059799          20      2975         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| pselect6 | 178 | 3.017 |
| readv | 242 | 4.102 |
| rt_sigprocmask | 357 | 6.051 |
| read | 177 | 3.000 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.65    0.009512          28       338           munmap
 12.11    0.006528          19       340           mmap
  9.88    0.005325          17       298           open
  8.03    0.004326          12       358           close
  7.98    0.004304          24       178         1 pselect6
  7.65    0.004122          17       242           readv
  7.36    0.003969          11       357           rt_sigprocmask
  6.42    0.003460          19       177           read
  4.29    0.002314          39        59           sendmsg
  3.61    0.001945          32        59           accept4
  3.57    0.001927          32        59           shutdown
  2.93    0.001582          26        59           lseek
  2.90    0.001562          13       118           getdents64
  2.64    0.001421          12       118           recvfrom
  1.06    0.000574           9        60           setsockopt
  0.92    0.000494           8        61           fcntl
  0.76    0.000411           6        60           getpid
  0.14    0.000074           3        21           writev
  0.05    0.000028          28         1         1 rt_sigreturn
  0.02    0.000011          11         1           socket
  0.02    0.000010          10         1           bind
  0.01    0.000005           5         1           listen
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.053904          18      2975         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.034 | 0.034 | 0.034 |
| close | 6.068 | 6.068 | 6.068 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 1.034 | 1.034 | 1.034 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 5.763 | 5.763 | 5.763 |
| munmap | 5.729 | 5.729 | 5.729 |
| open | 5.051 | 5.051 | 5.051 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.102 | 4.102 | 4.102 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.051 | 6.051 | 6.051 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 50.424 | 50.424 | 50.424 |
| uname | 0.017 | 0.017 | 0.017 |
| writev | 0.356 | 0.356 | 0.356 |

#### microagent-stdout-http-push-static — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.92    0.004086          13       308           open
 13.62    0.002941          11       250           readv
 13.00    0.002808          17       161           munmap
 11.97    0.002585          14       183           read
 10.10    0.002182           7       308           close
  9.20    0.001987          12       163           mmap
  5.16    0.001114          18        61           lseek
  5.00    0.001080           8       122           getdents64
  4.15    0.000896          14        61         1 pselect6
  3.85    0.000832           6       123           rt_sigprocmask
  1.88    0.000407           6        61           write
  1.41    0.000304           4        64           fcntl
  1.20    0.000259           4        62           getpid
  0.51    0.000110           5        21           writev
  0.02    0.000004           4         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.021595          11      1958         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| munmap | 161 | 2.639 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.58    0.007210          23       308           open
 14.66    0.005137          20       250           readv
 11.31    0.003963          21       183           read
 11.23    0.003934          24       161           munmap
 10.38    0.003636          11       308           close
  8.27    0.002896          17       163           mmap
  4.93    0.001728          28        61           lseek
  4.92    0.001724          14       122           getdents64
  4.30    0.001505          12       123           rt_sigprocmask
  3.79    0.001328          21        61         1 pselect6
  2.33    0.000817          13        61           write
  1.42    0.000496           7        64           fcntl
  1.36    0.000475           7        62           getpid
  0.46    0.000161           7        21           writev
  0.08    0.000027          27         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.035037          17      1958         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| munmap | 161 | 2.639 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| writev | 21 | 0.344 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.03    0.006522          21       308           open
 14.07    0.004582          18       250           readv
 11.56    0.003763          20       183           read
 11.54    0.003758          23       161           munmap
 10.63    0.003461          11       308           close
  8.83    0.002876          17       163           mmap
  5.18    0.001686          27        61           lseek
  4.92    0.001601          13       122           getdents64
  4.18    0.001361          11       123           rt_sigprocmask
  4.00    0.001302          21        61         1 pselect6
  2.22    0.000722          11        61           write
  1.49    0.000484           7        64           fcntl
  1.36    0.000443           7        62           getpid
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0        21           writev
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.032561          16      1958         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 5.049 | 5.049 | 5.049 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.049 | 1.049 | 1.049 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.016 | 2.016 | 2.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.098 | 32.098 | 32.098 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.000 | 1.000 | 1.000 |
| writev | 0.344 | 0.344 | 0.344 |

#### microagent-stdout-http-push-static — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| connect | 61 | 1.000 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| brk | 2 | 0.033 |
| arch_prctl | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| set_tid_address | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| uname | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 12.82    0.007835          25       308           open
  9.56    0.005841          15       369           close
  9.44    0.005768          94        61        61 connect
  8.88    0.005430          21       250           readv
  8.03    0.004909          30       161           munmap
  7.77    0.004752          25       183           read
  6.91    0.004226          20       207           writev
  5.17    0.003157          19       163           mmap
  4.83    0.002954          48        61           sendmsg
  4.38    0.002676          10       245           rt_sigprocmask
  3.66    0.002240          36        61           lseek
  2.89    0.001768          14       122           getdents64
  2.74    0.001675          27        61           recvfrom
  2.51    0.001532          25        61           socket
  2.15    0.001315          10       122           setsockopt
  1.92    0.001171          19        61         1 pselect6
  1.78    0.001087           8       122           fcntl
  1.33    0.000815          13        61           ppoll
  1.23    0.000754          12        61           getsockopt
  0.92    0.000561         561         1           execve
  0.81    0.000497           8        62           getpid
  0.07    0.000042          21         2           brk
  0.05    0.000031          31         1           arch_prctl
  0.05    0.000029           9         3           rt_sigaction
  0.04    0.000025          25         1           set_tid_address
  0.03    0.000018          18         1         1 rt_sigreturn
  0.02    0.000013          13         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.061121          21      2812        63 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| connect | 61 | 1.000 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| fcntl | 122 | 2.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| brk | 2 | 0.033 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.62    0.010162          32       308           open
  9.46    0.007059          19       369           close
  9.11    0.006800          27       250           readv
  8.49    0.006335         103        61        61 connect
  7.75    0.005779          35       161           munmap
  7.70    0.005747          31       183           read
  7.07    0.005277          25       207           writev
  5.85    0.004365          26       163           mmap
  5.38    0.004012          65        61           sendmsg
  4.31    0.003212          13       245           rt_sigprocmask
  3.40    0.002533          41        61           lseek
  3.00    0.002235          36        61           recvfrom
  2.94    0.002195          17       122           getdents64
  2.39    0.001782          29        61           socket
  2.15    0.001607          26        61         1 pselect6
  1.75    0.001303          10       122           fcntl
  1.73    0.001294          10       122           setsockopt
  1.18    0.000877          14        61           ppoll
  0.98    0.000733          12        61           getsockopt
  0.84    0.000626          10        62           getpid
  0.75    0.000561         561         1           execve
  0.08    0.000056          18         3           rt_sigaction
  0.03    0.000019          19         1         1 rt_sigreturn
  0.02    0.000014          14         1           arch_prctl
  0.02    0.000012          12         1           uname
  0.01    0.000011          11         1           set_tid_address
  0.00    0.000000           0         2           brk
------ ----------- ----------- --------- --------- ----------------
100.00    0.074606          26      2812        63 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| connect | 61 | 1.000 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| fcntl | 122 | 2.000 |
| setsockopt | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.14    0.009857          32       308           open
  9.49    0.007120          19       369           close
  8.91    0.006681          26       250           readv
  8.85    0.006640          41       161           munmap
  8.22    0.006162         101        61        61 connect
  8.09    0.006064          33       183           read
  6.69    0.005015          24       207           writev
  6.36    0.004772          29       163           mmap
  4.81    0.003607          59        61           sendmsg
  4.43    0.003324          13       245           rt_sigprocmask
  3.53    0.002648          43        61           lseek
  3.11    0.002334          19       122           getdents64
  2.67    0.002004          32        61           recvfrom
  2.29    0.001719          28        61           socket
  2.10    0.001578          25        61         1 pselect6
  2.01    0.001511          12       122           fcntl
  2.01    0.001510          12       122           setsockopt
  1.32    0.000990          16        61           ppoll
  1.19    0.000890          14        61           getsockopt
  0.75    0.000562           9        62           getpid
  0.02    0.000012          12         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.075000          26      2812        63 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 6.049 | 6.049 | 6.049 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 2.000 | 2.000 | 2.000 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| ppoll | 1.000 | 1.000 | 1.000 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.016 | 4.016 | 4.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.098 | 46.098 | 46.098 |
| uname | 0.016 | 0.016 | 0.016 |
| writev | 3.393 | 3.393 | 3.393 |

#### microagent-stdout-http-pull-static — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| munmap | 161 | 2.639 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| uname | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.28    0.008003          25       308           open
 13.13    0.005182          20       250           readv
 11.59    0.004574          24       183           read
 10.66    0.004205          26       161           munmap
  9.71    0.003831          12       308           close
  9.28    0.003662          22       163           mmap
  5.04    0.001987          32        61           lseek
  4.83    0.001906          15       123           rt_sigprocmask
  4.60    0.001813          14       122           getdents64
  4.31    0.001700          27        61         1 pselect6
  1.98    0.000783          12        61           write
  1.41    0.000556           8        64           fcntl
  1.20    0.000474           7        62           getpid
  0.91    0.000361         361         1           execve
  0.80    0.000317          15        21           writev
  0.08    0.000031          31         1         1 rt_sigreturn
  0.05    0.000021          10         2           brk
  0.05    0.000020           6         3           rt_sigaction
  0.04    0.000014          14         1           arch_prctl
  0.02    0.000008           8         1           set_tid_address
  0.02    0.000007           7         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.039455          20      1958         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| getdents64 | 122 | 2.000 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| execve | 1 | 0.016 |
| writev | 21 | 0.344 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.32    0.009068          29       308           open
 12.98    0.005793          23       250           readv
 11.75    0.005244          32       161           munmap
 10.76    0.004801          26       183           read
 10.70    0.004777          15       308           close
  8.85    0.003949          24       163           mmap
  5.03    0.002243          18       122           getdents64
  5.00    0.002233          36        61           lseek
  4.27    0.001907          15       123           rt_sigprocmask
  3.78    0.001686          27        61         1 pselect6
  2.10    0.000937          15        61           write
  1.45    0.000646          10        64           fcntl
  1.21    0.000541           8        62           getpid
  0.90    0.000401         401         1           execve
  0.76    0.000339          16        21           writev
  0.06    0.000026           8         3           rt_sigaction
  0.04    0.000020          10         2           brk
  0.02    0.000007           7         1           uname
  0.02    0.000007           7         1           arch_prctl
  0.01    0.000006           6         1           set_tid_address
  0.01    0.000005           5         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.044636          22      1958         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.62    0.006680          21       308           open
 13.47    0.004587          18       250           readv
 12.86    0.004380          27       161           munmap
 11.26    0.003834          20       183           read
  9.95    0.003389          11       308           close
  9.25    0.003150          19       163           mmap
  4.85    0.001652          27        61           lseek
  4.71    0.001605          13       122           getdents64
  4.51    0.001537          12       123           rt_sigprocmask
  3.86    0.001315          21        61         1 pselect6
  2.13    0.000725          11        61           write
  1.43    0.000486           7        64           fcntl
  1.38    0.000471           7        62           getpid
  0.64    0.000218          10        21           writev
  0.05    0.000018          18         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.034047          17      1958         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 5.049 | 5.049 | 5.049 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.049 | 1.049 | 1.049 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.016 | 2.016 | 2.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.098 | 32.098 | 32.098 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.000 | 1.000 | 1.000 |
| writev | 0.344 | 0.344 | 0.344 |

#### microagent-stdout-http-pull-static — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| readv | 242 | 4.102 |
| close | 358 | 6.068 |
| read | 177 | 3.000 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| lseek | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.36    0.009357          27       338           munmap
 12.83    0.006917          20       340           mmap
 10.69    0.005762          19       298           open
  8.07    0.004348          17       242           readv
  8.06    0.004343          12       358           close
  7.28    0.003926          22       177           read
  7.00    0.003773          21       178         1 pselect6
  6.66    0.003588          10       357           rt_sigprocmask
  4.08    0.002200          37        59           sendmsg
  3.58    0.001929          32        59           accept4
  3.03    0.001631          27        59           shutdown
  3.02    0.001629          13       118           getdents64
  3.00    0.001619          27        59           lseek
  2.54    0.001368          11       118           recvfrom
  0.97    0.000524           8        60           setsockopt
  0.94    0.000508           8        61           fcntl
  0.82    0.000442           7        60           getpid
  0.04    0.000024           1        21           writev
  0.01    0.000005           5         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.053893          18      2975         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| read | 177 | 3.000 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| writev | 21 | 0.356 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.87    0.009315          27       338           munmap
 12.13    0.006323          18       340           mmap
  9.84    0.005130          17       298           open
  7.77    0.004052          11       358           close
  7.67    0.004000          16       242           readv
  7.57    0.003945          22       178         1 pselect6
  7.08    0.003691          10       357           rt_sigprocmask
  6.85    0.003572          20       177           read
  4.63    0.002411          40        59           sendmsg
  3.63    0.001894          32        59           accept4
  3.52    0.001837          31        59           shutdown
  3.16    0.001645          27        59           lseek
  2.76    0.001439          12       118           getdents64
  2.61    0.001359          11       118           recvfrom
  1.16    0.000606          10        60           setsockopt
  0.79    0.000413           6        60           getpid
  0.78    0.000406           6        61           fcntl
  0.16    0.000083           3        21           writev
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.052121          17      2975         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| read | 177 | 3.000 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| execve | 1 | 0.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| socket | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| set_tid_address | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| brk | 2 | 0.034 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.56    0.010819          32       338           munmap
 12.23    0.007535          22       340           mmap
 10.02    0.006177          20       298           open
  8.07    0.004972          13       358           close
  7.84    0.004831          19       242           readv
  7.28    0.004484          25       178         1 pselect6
  6.89    0.004246          23       177           read
  6.71    0.004132          11       357           rt_sigprocmask
  3.83    0.002358          39        59           sendmsg
  3.43    0.002116          35        59           accept4
  3.32    0.002043          34        59           shutdown
  3.08    0.001900          32        59           lseek
  2.74    0.001691          14       118           getdents64
  2.34    0.001439          12       118           recvfrom
  1.15    0.000707          11        60           setsockopt
  0.97    0.000597         597         1           execve
  0.88    0.000544           8        61           fcntl
  0.75    0.000465           7        60           getpid
  0.55    0.000342          16        21           writev
  0.07    0.000044          44         1           socket
  0.06    0.000034          11         3           rt_sigaction
  0.05    0.000031          31         1           set_tid_address
  0.05    0.000029          29         1           arch_prctl
  0.05    0.000028          14         2           brk
  0.04    0.000023          23         1           bind
  0.03    0.000021          21         1           listen
  0.02    0.000011          11         1           uname
  0.00    0.000003           3         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.061622          20      2975         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.034 | 0.034 | 0.034 |
| close | 6.068 | 6.068 | 6.068 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 1.034 | 1.034 | 1.034 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 5.763 | 5.763 | 5.763 |
| munmap | 5.729 | 5.729 | 5.729 |
| open | 5.051 | 5.051 | 5.051 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.102 | 4.102 | 4.102 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.051 | 6.051 | 6.051 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 50.424 | 50.424 | 50.424 |
| uname | 0.017 | 0.017 | 0.017 |
| writev | 0.356 | 0.356 | 0.356 |

#### microagent-http-push-http-pull-static — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| munmap | 161 | 2.639 |
| connect | 61 | 1.000 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| uname | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.06    0.008395          27       308           open
  9.37    0.006022          16       369           close
  9.29    0.005970          37       161           munmap
  8.69    0.005585          91        61        61 connect
  8.56    0.005505          22       250           readv
  7.21    0.004638          25       183           read
  7.15    0.004598          22       207           writev
  6.19    0.003977          24       163           mmap
  4.73    0.003043          49        61           sendmsg
  4.34    0.002789          11       245           rt_sigprocmask
  3.00    0.001927          31        61           lseek
  2.90    0.001867          15       122           getdents64
  2.79    0.001793          29        61           recvfrom
  2.49    0.001603          26        61           socket
  2.10    0.001351          22        61         1 pselect6
  2.03    0.001304          10       122           setsockopt
  1.87    0.001202           9       122           fcntl
  1.25    0.000805          13        61           ppoll
  1.05    0.000677          11        61           getsockopt
  0.88    0.000563         563         1           execve
  0.86    0.000556           8        62           getpid
  0.07    0.000043          14         3           rt_sigaction
  0.04    0.000028          14         2           brk
  0.02    0.000014          14         1           arch_prctl
  0.02    0.000013          13         1           set_tid_address
  0.02    0.000011          11         1           uname
  0.01    0.000009           9         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.064288          22      2812        63 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| connect | 61 | 1.000 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| recvfrom | 61 | 1.000 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| socket | 61 | 1.000 |
| fcntl | 122 | 2.000 |
| setsockopt | 122 | 2.000 |
| getsockopt | 61 | 1.000 |
| ppoll | 61 | 1.000 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 12.41    0.006134          19       308           open
 10.46    0.005168          14       369           close
  8.75    0.004325          70        61        61 connect
  8.43    0.004166          16       250           readv
  8.26    0.004081          25       161           munmap
  7.50    0.003707          20       183           read
  6.76    0.003342          16       207           writev
  5.79    0.002864          17       163           mmap
  4.88    0.002413          39        61           sendmsg
  4.19    0.002073           8       245           rt_sigprocmask
  3.32    0.001640          26        61           recvfrom
  3.27    0.001617          26        61           lseek
  3.27    0.001617          13       122           getdents64
  2.75    0.001361          22        61         1 pselect6
  2.67    0.001321          21        61           socket
  2.02    0.000999           8       122           fcntl
  1.96    0.000971           7       122           setsockopt
  1.26    0.000621          10        61           getsockopt
  1.23    0.000610          10        61           ppoll
  0.79    0.000392           6        62           getpid
  0.02    0.000008           8         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.049430          17      2812        63 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| connect | 61 | 1.000 |
| munmap | 161 | 2.639 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| socket | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.61    0.009192          29       308           open
 10.23    0.006910          18       369           close
  9.24    0.006236          24       250           readv
  8.43    0.005695          31       183           read
  8.13    0.005490          90        61        61 connect
  7.68    0.005185          32       161           munmap
  6.67    0.004504          21       207           writev
  5.64    0.003805          23       163           mmap
  4.54    0.003066          50        61           sendmsg
  4.16    0.002809          11       245           rt_sigprocmask
  3.62    0.002444          40        61           lseek
  3.14    0.002118          34        61           recvfrom
  2.74    0.001851          15       122           getdents64
  2.29    0.001544          25        61         1 pselect6
  2.25    0.001521          24        61           socket
  1.80    0.001214           9       122           setsockopt
  1.77    0.001197           9       122           fcntl
  1.20    0.000810          13        61           ppoll
  1.00    0.000675          11        61           getsockopt
  0.85    0.000573         573         1           execve
  0.76    0.000515           8        62           getpid
  0.08    0.000057          19         3           rt_sigaction
  0.05    0.000035          17         2           brk
  0.05    0.000035          35         1         1 rt_sigreturn
  0.03    0.000018          18         1           arch_prctl
  0.02    0.000012          12         1           uname
  0.01    0.000010          10         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.067521          24      2812        63 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 6.049 | 6.049 | 6.049 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 2.000 | 2.000 | 2.000 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| ppoll | 1.000 | 1.000 | 1.000 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.016 | 4.016 | 4.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.098 | 46.098 | 46.098 |
| uname | 0.016 | 0.016 | 0.016 |
| writev | 3.393 | 3.393 | 3.393 |

#### microagent-http-push-http-pull-static — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| read | 177 | 3.000 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.19    0.008919          26       338           munmap
 11.74    0.006090          17       340           mmap
 10.51    0.005456          18       298           open
  8.37    0.004343          12       358           close
  8.04    0.004173          17       242           readv
  7.51    0.003896          22       177           read
  7.36    0.003820          21       178         1 pselect6
  6.66    0.003454           9       357           rt_sigprocmask
  4.42    0.002292          38        59           sendmsg
  3.38    0.001752          29        59           shutdown
  3.31    0.001716          29        59           accept4
  3.07    0.001595          27        59           lseek
  2.92    0.001516          12       118           getdents64
  2.51    0.001300          11       118           recvfrom
  1.14    0.000593           9        60           setsockopt
  0.88    0.000458           7        61           fcntl
  0.78    0.000405           6        60           getpid
  0.18    0.000093           4        21           writev
  0.04    0.000023          23         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.051894          17      2975         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| read | 177 | 3.000 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| lseek | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 18.75    0.009150          27       338           munmap
 11.95    0.005834          17       340           mmap
  9.82    0.004794          16       298           open
  8.34    0.004069          11       358           close
  7.63    0.003722          15       242           readv
  7.20    0.003515          19       178         1 pselect6
  6.79    0.003315          18       177           read
  6.68    0.003259           9       357           rt_sigprocmask
  4.55    0.002220          37        59           sendmsg
  3.65    0.001780          30        59           shutdown
  3.23    0.001576          26        59           accept4
  2.93    0.001430          12       118           getdents64
  2.84    0.001388          23        59           lseek
  2.57    0.001252          10       118           recvfrom
  1.22    0.000595           9        60           setsockopt
  0.85    0.000417           6        61           fcntl
  0.73    0.000357           5        60           getpid
  0.20    0.000096           4        21           writev
  0.02    0.000012          12         1         1 rt_sigreturn
  0.02    0.000009           9         1           socket
  0.01    0.000007           7         1           bind
  0.01    0.000004           4         1           listen
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.048801          16      2975         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| read | 177 | 3.000 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| lseek | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| execve | 1 | 0.017 |
| writev | 21 | 0.356 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| arch_prctl | 1 | 0.017 |
| uname | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.77    0.010175          30       338           munmap
 12.54    0.007180          21       340           mmap
 10.34    0.005922          19       298           open
  8.16    0.004670          13       358           close
  7.87    0.004504          18       242           readv
  7.10    0.004063          22       178         1 pselect6
  6.95    0.003980          22       177           read
  6.58    0.003767          10       357           rt_sigprocmask
  4.00    0.002292          38        59           sendmsg
  3.48    0.001993          33        59           accept4
  3.26    0.001866          31        59           shutdown
  3.12    0.001788          15       118           getdents64
  3.02    0.001727          29        59           lseek
  2.48    0.001418          12       118           recvfrom
  0.98    0.000563           9        60           setsockopt
  0.89    0.000508           8        61           fcntl
  0.74    0.000421           7        60           getpid
  0.49    0.000278         278         1           execve
  0.20    0.000112           5        21           writev
  0.02    0.000009           4         2           brk
  0.02    0.000009           3         3           rt_sigaction
  0.01    0.000008           8         1           arch_prctl
  0.01    0.000004           4         1           uname
  0.01    0.000004           4         1           set_tid_address
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
------ ----------- ----------- --------- --------- ----------------
100.00    0.057261          19      2975         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.034 | 0.034 | 0.034 |
| close | 6.068 | 6.068 | 6.068 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 1.034 | 1.034 | 1.034 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 5.763 | 5.763 | 5.763 |
| munmap | 5.729 | 5.729 | 5.729 |
| open | 5.051 | 5.051 | 5.051 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.102 | 4.102 | 4.102 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.051 | 6.051 | 6.051 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 50.424 | 50.424 | 50.424 |
| uname | 0.017 | 0.017 | 0.017 |
| writev | 0.356 | 0.356 | 0.356 |

#### microagent-full-static — STDOUT

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| getdents64 | 122 | 2.000 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.40    0.008363          27       308           open
 13.79    0.005652          22       250           readv
 13.12    0.005380          33       161           munmap
 10.71    0.004390          23       183           read
 10.61    0.004348          14       308           close
  9.27    0.003801          23       163           mmap
  4.61    0.001888          15       122           getdents64
  4.46    0.001828          29        61           lseek
  4.44    0.001820          14       123           rt_sigprocmask
  3.46    0.001419          23        61         1 pselect6
  2.19    0.000899          14        61           write
  1.43    0.000585           9        64           fcntl
  1.40    0.000572           9        62           getpid
  0.12    0.000051           2        21           writev
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1         1 rt_sigreturn
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.040996          20      1958         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| rt_sigprocmask | 123 | 2.016 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| rt_sigreturn | 1 | 0.016 |
| uname | 1 | 0.016 |
| execve | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.44    0.005571          18       308           open
 13.35    0.003827          15       250           readv
 11.70    0.003353          20       161           munmap
 10.83    0.003103          16       183           read
 10.39    0.002978           9       308           close
  9.48    0.002716          16       163           mmap
  5.24    0.001501          24        61           lseek
  4.80    0.001376          11       122           getdents64
  4.41    0.001264          10       123           rt_sigprocmask
  4.18    0.001197          19        61         1 pselect6
  2.10    0.000602           9        61           write
  1.55    0.000445           6        64           fcntl
  1.21    0.000348           5        62           getpid
  0.99    0.000285          13        21           writev
  0.11    0.000032          16         2           brk
  0.10    0.000029           9         3           rt_sigaction
  0.09    0.000025          25         1         1 rt_sigreturn
  0.03    0.000010          10         1           uname
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.028662          14      1958         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| close | 308 | 5.049 |
| mmap | 163 | 2.672 |
| lseek | 61 | 1.000 |
| rt_sigprocmask | 123 | 2.016 |
| getdents64 | 122 | 2.000 |
| pselect6 | 61 | 1.000 |
| write | 61 | 1.000 |
| fcntl | 64 | 1.049 |
| getpid | 62 | 1.016 |
| writev | 21 | 0.344 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 1958 | 32.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 20.34    0.008578          27       308           open
 13.70    0.005778          23       250           readv
 11.60    0.004891          30       161           munmap
 11.42    0.004816          26       183           read
 10.43    0.004400          14       308           close
  8.90    0.003755          23       163           mmap
  4.96    0.002090          34        61           lseek
  4.70    0.001983          16       123           rt_sigprocmask
  4.61    0.001944          15       122           getdents64
  4.24    0.001788          29        61         1 pselect6
  2.06    0.000870          14        61           write
  1.36    0.000572           8        64           fcntl
  1.20    0.000506           8        62           getpid
  0.38    0.000160           7        21           writev
  0.09    0.000038          38         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.042169          21      1958         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 5.049 | 5.049 | 5.049 |
| collections | 61.000 | 61.000 | 61.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 1.049 | 1.049 | 1.049 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 2.016 | 2.016 | 2.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| total | 32.098 | 32.098 | 32.098 |
| uname | 0.016 | 0.016 | 0.016 |
| write | 1.000 | 1.000 | 1.000 |
| writev | 0.344 | 0.344 | 0.344 |

#### microagent-full-static — HTTP Push

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| connect | 61 | 1.000 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| getpid | 62 | 1.016 |
| rt_sigreturn | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigaction | 3 | 0.049 |
| execve | 1 | 0.016 |
| uname | 1 | 0.016 |
| arch_prctl | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.17    0.008495          27       308           open
  9.67    0.006235         102        61        61 connect
  9.15    0.005902          15       369           close
  8.86    0.005715          22       250           readv
  8.00    0.005161          32       161           munmap
  7.50    0.004837          26       183           read
  6.41    0.004134          19       207           writev
  5.98    0.003857          23       163           mmap
  4.88    0.003151          51        61           sendmsg
  4.69    0.003026          12       245           rt_sigprocmask
  3.37    0.002176          35        61           lseek
  3.03    0.001955          16       122           getdents64
  2.82    0.001816          29        61           recvfrom
  2.60    0.001677          27        61           socket
  2.46    0.001584          25        61         1 pselect6
  2.17    0.001398          11       122           setsockopt
  1.90    0.001223          10       122           fcntl
  1.37    0.000886          14        61           ppoll
  1.16    0.000751          12        61           getsockopt
  0.80    0.000517           8        62           getpid
  0.02    0.000011          11         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.064507          22      2812        63 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| close | 369 | 6.049 |
| readv | 250 | 4.098 |
| connect | 61 | 1.000 |
| munmap | 161 | 2.639 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| recvfrom | 61 | 1.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| set_tid_address | 1 | 0.016 |
| rt_sigaction | 3 | 0.049 |
| brk | 2 | 0.033 |
| arch_prctl | 1 | 0.016 |
| uname | 1 | 0.016 |
| rt_sigreturn | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.19    0.008363          27       308           open
  9.48    0.006007          16       369           close
  9.05    0.005740          22       250           readv
  8.98    0.005692          93        61        61 connect
  8.67    0.005498          34       161           munmap
  7.22    0.004575          25       183           read
  6.72    0.004262          20       207           writev
  5.92    0.003751          23       163           mmap
  4.71    0.002987          48        61           sendmsg
  4.35    0.002755          11       245           rt_sigprocmask
  3.13    0.001985          32        61           lseek
  3.09    0.001961          16       122           getdents64
  2.80    0.001774          29        61           recvfrom
  2.53    0.001607          26        61           socket
  2.22    0.001408          23        61         1 pselect6
  1.92    0.001217           9       122           setsockopt
  1.79    0.001135           9       122           fcntl
  1.19    0.000753          12        61           ppoll
  1.03    0.000652          10        61           getsockopt
  0.98    0.000622         622         1           execve
  0.84    0.000535           8        62           getpid
  0.05    0.000033          33         1           set_tid_address
  0.05    0.000029           9         3           rt_sigaction
  0.04    0.000028          14         2           brk
  0.02    0.000014          14         1           arch_prctl
  0.02    0.000011          11         1           uname
  0.00    0.000003           3         1         1 rt_sigreturn
------ ----------- ----------- --------- --------- ----------------
100.00    0.063397          22      2812        63 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 61

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| open | 308 | 5.049 |
| connect | 61 | 1.000 |
| close | 369 | 6.049 |
| munmap | 161 | 2.639 |
| readv | 250 | 4.098 |
| read | 183 | 3.000 |
| writev | 207 | 3.393 |
| mmap | 163 | 2.672 |
| sendmsg | 61 | 1.000 |
| rt_sigprocmask | 245 | 4.016 |
| lseek | 61 | 1.000 |
| recvfrom | 61 | 1.000 |
| getdents64 | 122 | 2.000 |
| socket | 61 | 1.000 |
| pselect6 | 61 | 1.000 |
| setsockopt | 122 | 2.000 |
| fcntl | 122 | 2.000 |
| ppoll | 61 | 1.000 |
| getsockopt | 61 | 1.000 |
| execve | 1 | 0.016 |
| getpid | 62 | 1.016 |
| rt_sigaction | 3 | 0.049 |
| arch_prctl | 1 | 0.016 |
| brk | 2 | 0.033 |
| rt_sigreturn | 1 | 0.016 |
| set_tid_address | 1 | 0.016 |
| uname | 1 | 0.016 |
| total | 2812 | 46.098 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 13.14    0.007306          23       308           open
  9.13    0.005075          83        61        61 connect
  9.04    0.005024          13       369           close
  8.96    0.004979          30       161           munmap
  8.61    0.004789          19       250           readv
  7.50    0.004172          22       183           read
  6.65    0.003696          17       207           writev
  6.00    0.003338          20       163           mmap
  4.98    0.002769          45        61           sendmsg
  4.44    0.002471          10       245           rt_sigprocmask
  3.30    0.001836          30        61           lseek
  2.95    0.001638          26        61           recvfrom
  2.84    0.001579          12       122           getdents64
  2.42    0.001344          22        61           socket
  2.30    0.001280          20        61         1 pselect6
  1.76    0.000980           8       122           setsockopt
  1.68    0.000932           7       122           fcntl
  1.17    0.000651          10        61           ppoll
  1.03    0.000572           9        61           getsockopt
  0.98    0.000547         547         1           execve
  0.81    0.000451           7        62           getpid
  0.11    0.000059          19         3           rt_sigaction
  0.06    0.000032          32         1           arch_prctl
  0.05    0.000029          14         2           brk
  0.05    0.000026          26         1         1 rt_sigreturn
  0.02    0.000012          12         1           set_tid_address
  0.02    0.000010          10         1           uname
------ ----------- ----------- --------- --------- ----------------
100.00    0.055597          19      2812        63 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| arch_prctl | 0.016 | 0.016 | 0.016 |
| brk | 0.033 | 0.033 | 0.033 |
| close | 6.049 | 6.049 | 6.049 |
| collections | 61.000 | 61.000 | 61.000 |
| connect | 1.000 | 1.000 | 1.000 |
| execve | 0.016 | 0.016 | 0.016 |
| fcntl | 2.000 | 2.000 | 2.000 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.016 | 1.016 | 1.016 |
| getsockopt | 1.000 | 1.000 | 1.000 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 2.672 | 2.672 | 2.672 |
| munmap | 2.639 | 2.639 | 2.639 |
| open | 5.049 | 5.049 | 5.049 |
| ppoll | 1.000 | 1.000 | 1.000 |
| pselect6 | 1.000 | 1.000 | 1.000 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.098 | 4.098 | 4.098 |
| recvfrom | 1.000 | 1.000 | 1.000 |
| rt_sigaction | 0.049 | 0.049 | 0.049 |
| rt_sigprocmask | 4.016 | 4.016 | 4.016 |
| rt_sigreturn | 0.016 | 0.016 | 0.016 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.016 | 0.016 | 0.016 |
| setsockopt | 2.000 | 2.000 | 2.000 |
| socket | 1.000 | 1.000 | 1.000 |
| total | 46.098 | 46.098 | 46.098 |
| uname | 0.016 | 0.016 | 0.016 |
| writev | 3.393 | 3.393 | 3.393 |

#### microagent-full-static — HTTP Pull

##### Trial 1 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| pselect6 | 178 | 3.017 |
| readv | 242 | 4.102 |
| read | 177 | 3.000 |
| rt_sigprocmask | 357 | 6.051 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| getpid | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| socket | 1 | 0.017 |
| rt_sigaction | 3 | 0.051 |
| brk | 2 | 0.034 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| uname | 1 | 0.017 |
| execve | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.62    0.008869          26       338           munmap
 11.54    0.005807          17       340           mmap
 10.11    0.005087          17       298           open
  8.29    0.004171          11       358           close
  7.65    0.003848          21       178         1 pselect6
  7.53    0.003791          15       242           readv
  7.25    0.003647          20       177           read
  6.90    0.003475           9       357           rt_sigprocmask
  4.30    0.002163          36        59           sendmsg
  3.50    0.001763          29        59           accept4
  3.45    0.001734          29        59           shutdown
  3.15    0.001585          26        59           lseek
  2.89    0.001455          12       118           getdents64
  2.47    0.001245          10       118           recvfrom
  1.02    0.000514           8        60           setsockopt
  0.86    0.000433           7        60           getpid
  0.86    0.000431           7        61           fcntl
  0.44    0.000219          10        21           writev
  0.06    0.000031          31         1         1 rt_sigreturn
  0.04    0.000018          18         1           socket
  0.02    0.000012           4         3           rt_sigaction
  0.02    0.000010           5         2           brk
  0.02    0.000010          10         1           bind
  0.01    0.000006           6         1           listen
  0.01    0.000004           4         1           uname
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.050328          16      2975         2 total
```

##### Trial 2 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| read | 177 | 3.000 |
| sendmsg | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| lseek | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 17.89    0.011206          33       338           munmap
 12.41    0.007772          22       340           mmap
 10.33    0.006474          21       298           open
  8.35    0.005229          14       358           close
  7.96    0.004984          20       242           readv
  7.17    0.004494          25       178         1 pselect6
  7.00    0.004384          12       357           rt_sigprocmask
  6.92    0.004338          24       177           read
  4.02    0.002519          42        59           sendmsg
  3.28    0.002055          34        59           accept4
  3.15    0.001971          16       118           getdents64
  3.11    0.001951          33        59           lseek
  3.10    0.001943          32        59           shutdown
  2.48    0.001556          13       118           recvfrom
  1.04    0.000652          10        60           setsockopt
  0.83    0.000517           8        61           fcntl
  0.82    0.000513           8        60           getpid
  0.12    0.000076           3        21           writev
  0.03    0.000017          17         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.062651          21      2975         2 total
```

##### Trial 3 / 3

Invalid collections or requests: 0

Measurement status: VALID

Completed collections: 59

| System call | Total calls | Calls per collection |
| --- | ---: | ---: |
| munmap | 338 | 5.729 |
| mmap | 340 | 5.763 |
| open | 298 | 5.051 |
| close | 358 | 6.068 |
| readv | 242 | 4.102 |
| pselect6 | 178 | 3.017 |
| rt_sigprocmask | 357 | 6.051 |
| read | 177 | 3.000 |
| sendmsg | 59 | 1.000 |
| shutdown | 59 | 1.000 |
| accept4 | 59 | 1.000 |
| lseek | 59 | 1.000 |
| getdents64 | 118 | 2.000 |
| recvfrom | 118 | 2.000 |
| setsockopt | 60 | 1.017 |
| fcntl | 61 | 1.034 |
| getpid | 60 | 1.017 |
| writev | 21 | 0.356 |
| rt_sigreturn | 1 | 0.017 |
| brk | 2 | 0.034 |
| rt_sigaction | 3 | 0.051 |
| socket | 1 | 0.017 |
| bind | 1 | 0.017 |
| listen | 1 | 0.017 |
| execve | 1 | 0.017 |
| uname | 1 | 0.017 |
| arch_prctl | 1 | 0.017 |
| set_tid_address | 1 | 0.017 |
| total | 2975 | 50.424 |

Raw strace summary:

```text
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
 19.05    0.012728          37       338           munmap
 11.61    0.007757          22       340           mmap
  9.89    0.006610          22       298           open
  8.16    0.005453          15       358           close
  7.60    0.005082          21       242           readv
  7.28    0.004868          27       178         1 pselect6
  7.04    0.004708          13       357           rt_sigprocmask
  6.83    0.004566          25       177           read
  4.39    0.002935          49        59           sendmsg
  3.62    0.002421          41        59           shutdown
  3.22    0.002150          36        59           accept4
  2.97    0.001984          33        59           lseek
  2.86    0.001909          16       118           getdents64
  2.48    0.001658          14       118           recvfrom
  1.15    0.000766          12        60           setsockopt
  0.87    0.000583           9        61           fcntl
  0.80    0.000535           8        60           getpid
  0.12    0.000081           3        21           writev
  0.05    0.000036          36         1         1 rt_sigreturn
  0.00    0.000000           0         2           brk
  0.00    0.000000           0         3           rt_sigaction
  0.00    0.000000           0         1           socket
  0.00    0.000000           0         1           bind
  0.00    0.000000           0         1           listen
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           uname
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
------ ----------- ----------- --------- --------- ----------------
100.00    0.066830          22      2975         2 total
```

##### Summary

Valid trials: 3 / 3

| Metric | Min | Median | Max |
| --- | ---: | ---: | ---: |
| accept4 | 1.000 | 1.000 | 1.000 |
| arch_prctl | 0.017 | 0.017 | 0.017 |
| bind | 0.017 | 0.017 | 0.017 |
| brk | 0.034 | 0.034 | 0.034 |
| close | 6.068 | 6.068 | 6.068 |
| collections | 59.000 | 59.000 | 59.000 |
| execve | 0.017 | 0.017 | 0.017 |
| fcntl | 1.034 | 1.034 | 1.034 |
| getdents64 | 2.000 | 2.000 | 2.000 |
| getpid | 1.017 | 1.017 | 1.017 |
| listen | 0.017 | 0.017 | 0.017 |
| lseek | 1.000 | 1.000 | 1.000 |
| mmap | 5.763 | 5.763 | 5.763 |
| munmap | 5.729 | 5.729 | 5.729 |
| open | 5.051 | 5.051 | 5.051 |
| pselect6 | 3.017 | 3.017 | 3.017 |
| read | 3.000 | 3.000 | 3.000 |
| readv | 4.102 | 4.102 | 4.102 |
| recvfrom | 2.000 | 2.000 | 2.000 |
| rt_sigaction | 0.051 | 0.051 | 0.051 |
| rt_sigprocmask | 6.051 | 6.051 | 6.051 |
| rt_sigreturn | 0.017 | 0.017 | 0.017 |
| sendmsg | 1.000 | 1.000 | 1.000 |
| set_tid_address | 0.017 | 0.017 | 0.017 |
| setsockopt | 1.017 | 1.017 | 1.017 |
| shutdown | 1.000 | 1.000 | 1.000 |
| socket | 0.017 | 0.017 | 0.017 |
| total | 50.424 | 50.424 | 50.424 |
| uname | 0.017 | 0.017 | 0.017 |
| writev | 0.356 | 0.356 | 0.356 |

### Notes

- Text, Data and BSS are GNU size aggregate values.
- Dynamic dependencies list direct ELF dependencies.
- Existing executables are reused without rebuilding.
- Binary source and build provenance are not independently verified.
- Different compilers, libraries and linking modes affect binary size.
- Hardware counters cover user space only.
- Measurements include process startup and shutdown.
- Cycle counts and cache behavior depend on the execution environment.
- HTTP Pull uses sequential curl requests over IPv4 loopback.
- Each HTTP Pull request uses a new connection.
- HTTP Push uses an ncat receiver over IPv4 loopback.
- The HTTP receiver responds with HTTP 204 and closes the connection.
- Five perf trials per case; three separate strace trials when --syscalls is specified.
- Statistics use valid trials only; missing syscall types count as zero within valid trials.
- Per-case summaries report minimum, median and maximum of per-trial values.
- System calls are measured separately using strace.
- Syscall counts include process startup and shutdown.
- Valid trials require at least 55 complete collections, no invalid collections, and valid counters.
- Collection validation checks 33 distinct metric names, the monitored PID and the final FD metric.
- HTTP Push validates Content-Length; HTTP Pull requires HTTP 200.
- Hardware counter running ratios must be reported as 100 percent.
