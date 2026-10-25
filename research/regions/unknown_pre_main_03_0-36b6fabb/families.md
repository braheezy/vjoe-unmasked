# Observed registry families

Selectors identify registry entries, not character/asset names or original files. The first row is only the scoped support tail. Kind +0x94, subtype +0x95 and registry selector +0x9A are distinct.

| Scoped family | Start | End | Functions | Bytes | Registry pair(s) |
|---|---|---|---:|---:|---|
| 15 support tail | `0x80060094` | `0x800600F4` | 1 | 96 | 15 pair is preceding 0x8021D070 |
| 16 | `0x800600F4` | `0x800619F0` | 21 | 6396 | 16 @ 0x8021D078 |
| 17 / D1 | `0x800619F0` | `0x80065A98` | 40 | 16552 | 17 @ 0x8021D080; D1 @ 0x8021D650 |
| 18 / 97 | `0x80065A98` | `0x80069AC8` | 40 | 16432 | 18 @ 0x8021D088; 97 @ 0x8021D480 |
| 1A | `0x80069AC8` | `0x80069E1C` | 7 | 852 | 1A @ 0x8021D098 |
| 1B | `0x80069E1C` | `0x8006A7EC` | 8 | 2512 | 1B @ 0x8021D0A0 |
| 1C | `0x8006A7EC` | `0x8006B690` | 16 | 3748 | 1C @ 0x8021D0A8 |
| 1D | `0x8006B690` | `0x8006C1C4` | 8 | 2868 | 1D @ 0x8021D0B0 |
| 1E | `0x8006C1C4` | `0x8006C754` | 8 | 1424 | 1E @ 0x8021D0B8 |
| 21 / 22 / 23; kind-indexed release support | `0x8006C754` | `0x8006DAE8` | 13 | 5012 | 21 @ 0x8021D0D0; 22 @ 0x8021D0D8; 23 @ 0x8021D0E0 |
| 24 | `0x8006DAE8` | `0x8006FD88` | 17 | 8864 | 24 @ 0x8021D0E8 |
| 25 / 28 / 2B | `0x8006FD88` | `0x80070094` | 7 | 780 | 25 @ 0x8021D0F0; 28 @ 0x8021D108; 2B @ 0x8021D120 |
