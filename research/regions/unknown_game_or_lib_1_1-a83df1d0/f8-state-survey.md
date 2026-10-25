# Event F8 switch survey

The original compare/branch tree was interpreted for each possible +0x90 byte value. Blocks below end at the next dispatched entry; shared branch targets can lie in another block. This is a code survey, not a recovered C switch or a complete runtime state graph.

| Decimal states | Entry | Next entry / block end | Direct callees in block | Tests |
|---|---|---|---|---|
| 0 | `0x8017b40c` | `0x8017b918` | fn_8009F3C4, fn_80192AA0, fn_80192C20, fn_800F47C8, fn_8018A344, fn_8009FEC0, fn_8018A6A0, fn_800A4308, fn_800F93A4, fn_800EA618, fn_800050EC, fn_80004FF8, fn_8012A368 | cmpwi r3, 0x0 |
| 1 | `0x8017b918` | `0x8017b9e8` | fn_800050EC, fn_80004FF8 | fcmpu cr0, f13, f0 |
| 2 | `0x8017b9e8` | `0x8017bb10` | fn_800050EC, fn_80004FF8, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800E348C | fcmpu cr0, f0, f12; fcmpu cr0, f13, f12 |
| 3 | `0x8017bb10` | `0x8017bbc0` | fn_800050EC, fn_80004FF8 | fcmpu cr0, f0, f12; fcmpu cr0, f13, f12 |
| 4 | `0x8017bbc0` | `0x8017bc08` | fn_8012A650, fn_800F93A4, fn_8011825C, fn_8000365C | cmpwi r3, 0x0 |
| 5 | `0x8017bc08` | `0x8017bc4c` | fn_800F93A4, fn_8011825C, fn_8000365C |  |
| 6 | `0x8017bc4c` | `0x8017bce0` |  | cmpwi r0, 0x8c |
| 7 | `0x8017bce0` | `0x8017bd60` | fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4 | cmpwi r0, 0x3c |
| 8 | `0x8017bd60` | `0x8017bdc0` | fn_8012A650, fn_800F93A4, fn_8011825C, fn_8000365C | cmpwi r3, 0x0 |
| 20 | `0x8017bdc0` | `0x8017bdd4` |  | cmpwi r0, 0x4d |
| 21 | `0x8017bdd4` | `0x8017bea4` | fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4, fn_8000365C, fn_8017D8EC | cmpwi r0, 0x1d |
| 22 | `0x8017bea4` | `0x8017bf34` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4, fn_8000365C, fn_8017D8EC | cmpwi r3, 0x0 |
| 23 | `0x8017bf34` | `0x8017c034` | fn_800F93A4, fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_8000365C, fn_8011C894 | cmpwi r0, 0xa; cmpwi r3, 0x0 |
| 24 | `0x8017c034` | `0x8017c0fc` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4, fn_8000365C, fn_8011C894 | cmpwi r3, 0x0 |
| 25 | `0x8017c0fc` | `0x8017c198` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4, fn_8000365C, fn_800E348C | cmpwi r3, 0x0 |
| 26 | `0x8017c198` | `0x8017c1f8` | fn_8011825C, fn_8000365C | cmpwi r0, 0x384 |
| 27 | `0x8017c1f8` | `0x8017c27c` | fn_800037B4, fn_8012A650, fn_8011825C, fn_8000365C, fn_800E348C | cmpwi r3, 0x0; cmpwi r3, 0x0 |
| 28 | `0x8017c27c` | `0x8017c2bc` | fn_8011825C, fn_8000365C, fn_800F93A4 | cmpwi r0, 0x5a |
| 29 | `0x8017c2bc` | `0x8017c34c` | fn_800E348C, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_8000365C | cmpwi r0, 0x3c; cmpwi r0, 0x5a |
| 30 | `0x8017c34c` | `0x8017c414` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_8000365C, fn_800F93A4, fn_800E348C | cmpwi r3, 0x0 |
| 40 | `0x8017c414` | `0x8017c4e8` | fn_800036DC, fn_8012A650, fn_8011C894, fn_8011825C, fn_8000365C, fn_800F93A4 | cmpwi r3, 0x0 |
| 41 | `0x8017c4e8` | `0x8017c610` | fn_800F93A4, fn_8011825C, fn_8000365C, fn_8009F844 | cmpwi r0, 0xa0; cmpwi r30, 0x1 |
| 42 | `0x8017c610` | `0x8017c67c` | fn_8011825C, fn_8000365C | cmpwi r0, 0x3c |
| 43 | `0x8017c67c` | `0x8017c6e4` | fn_8011825C, fn_8000365C | cmpwi r0, 0x3c |
| 44 | `0x8017c6e4` | `0x8017c770` | fn_800F93A4, fn_8011825C, fn_8000365C | cmpwi r0, 0x3c |
| 45 | `0x8017c770` | `0x8017c7cc` | fn_800F93A4 |  |
| 60 | `0x8017c7cc` | `0x8017c880` | fn_800037B4, fn_8011825C, fn_8000365C, fn_8011C894 | cmpwi r3, 0x0 |
| 61 | `0x8017c880` | `0x8017c9bc` | fn_800E28FC, fn_8018B3E4, fn_8009F844 | cmpwi r0, 0x3c |
| 62 | `0x8017c9bc` | `0x8017ca7c` | fn_8011825C, fn_8000365C, fn_800F93A4, fn_800E28FC | cmpwi r0, 0xc8 |
| 63 | `0x8017ca7c` | `0x8017cb24` | fn_800E7120, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4 | cmpwi r0, 0x0; cmpwi r30, 0x3b; cmpwi r0, 0x78 |
| 64 | `0x8017cb24` | `0x8017cc0c` | fn_8012A650, fn_800E348C, fn_8011825C, fn_8000365C | cmpwi r3, 0x0 |
| 65 | `0x8017cc0c` | `0x8017ccf0` | fn_800036DC, fn_800F93A4, fn_8011825C, fn_8000365C, fn_800EA618, fn_800D8464 | cmpwi r0, 0x1e |
| 66 | `0x8017ccf0` | `0x8017cd74` | fn_8011825C, fn_8000365C, fn_800F93A4 |  |
| 67 | `0x8017cd74` | `0x8017cdf8` | fn_800F93A4, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0 | cmpwi r0, 0x64; cmpwi r0, 0x78 |
| 68 | `0x8017cdf8` | `0x8017ce4c` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0 | cmpwi r3, 0x0 |
| 69 | `0x8017ce4c` | `0x8017cea0` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0 | cmpwi r3, 0x0 |
| 70 | `0x8017cea0` | `0x8017d050` | fn_8012A650, fn_8012A5D0, fn_8011825C, fn_800D8464, fn_801920D0, fn_800F93A4, fn_8000365C, fn_8011C894 | cmpwi r3, 0x0 |
| 80 | `0x8017d050` | `0x8017d29c` | fn_8012A650, fn_8017D8EC, fn_800EA618, fn_8011C894, fn_8011825C, fn_8000365C | fcmpu cr0, f0, f12; cmpwi r3, 0x0 |
| 81 | `0x8017d29c` | `0x8017d398` | fn_80188E78, fn_8012A5D0, fn_801920D0, fn_800F93A4, fn_8017D8EC | cmpwi r3, 0x0 |
| 82 | `0x8017d398` | `0x8017d3b4` | fn_8012A650 | cmpwi r3, 0x0 |
| 83 | `0x8017d3b4` | `0x8017d414` | fn_800A4308, fn_800F93A4 | cmpwi r0, 0xf |
| 84 | `0x8017d414` | `0x8017d5a8` | fn_80005378, fn_8012A5D0, fn_8011825C, fn_8000365C, fn_800E348C, fn_801920D0, fn_800D8464 | cmpwi r0, 0x1e; cmpwi r0, 0x4b |
| 85 | `0x8017d5a8` | `0x8017d71c` | fn_8012A650, fn_800050EC, fn_80004FF8, fn_800F93A4, fn_800EA618 | cmpwi r3, 0x0 |
| 86 | `0x8017d71c` | `0x8017d7c8` | fn_800E28FC | cmpwi r0, 0x3c |
| 87 | `0x8017d7c8` | `0x8017d84c` | fn_800E2A20 | cmpwi r3, 0x0 |
| 100 | `0x8017d84c` | `0x8017d85c` |  |  |
| 101 | `0x8017d85c` | `0x8017d878` | fn_8018AF60 | cmpwi r3, 0x0 |
| 110 | `0x8017d878` | `0x8017d8d4` | fn_800E28FC, fn_8018A744, fn_8019CF9C, fn_800E0E2C, fn_8018A220 |  |
