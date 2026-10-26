# Internal responsibility families

These subdivisions explain table membership inside four coarse proposed units. They do not request additional splits or recover historical filenames. Selectors are hexadecimal registry indices, distinct from kind/subtype fields.

| Family | Start | End exclusive | Functions | Bytes | Registry selectors | Dispatch evidence |
|---|---|---|---:|---:|---|---|
| 91/96/B9 tail | `0x8009A538` | `0x8009CE80` | 15 | 10568 | 91,96,B9 | 0x8021C944 / 0x8021C960 / 0x8021C9E0 |
| 94/E5 | `0x8009CE80` | `0x8009D1A0` | 9 | 800 | 94,E5 | 0x8021CBF4 |
| 56/99/9A/9B/B6 | `0x8009D1A0` | `0x8009D758` | 7 | 1464 | 56,99,9A,9B,B6 | 0x8021CE40 |
| 8C/9C/9D/AB/AC/B1 | `0x8009D758` | `0x8009E9A4` | 17 | 4684 | 8C,9C,9D,AB,AC,B1 | 0x8021CE94 / 0x8021CEB0 |
| 9F | `0x8009E9A4` | `0x8009F0F8` | 11 | 1876 | 9F | 0x8021CF9C / 0x8021CFB8 |
| Shared actor services | `0x8009F0F8` | `0x800A4344` | 78 | 21068 |  | Global registry 0x8021CFC8; explicit callbacks |
| A0 | `0x800A4344` | `0x800A5BC0` | 19 | 6268 | A0 | 0x8021D7C8 / 0x8021D7E8 / 0x8021D80C |
| A1 | `0x800A5BC0` | `0x800A6014` | 11 | 1108 | A1 | 0x8021D9B0 / 0x8021D9D0 / 0x8021D9D8 |
| A2 | `0x800A6014` | `0x800A7AE8` | 18 | 6868 | A2 | 0x8021DB3C / 0x8021DB58 / 0x8021DB64 |
| A3 | `0x800A7AE8` | `0x800A7C80` | 7 | 408 | A3 | 0x8021DE20 |
| A4 | `0x800A7C80` | `0x800AA66C` | 39 | 10732 | A4 | 0x8021DE3C / 0x8021DE58 / 0x8021DEE4; substage arrays |
| A5 front | `0x800AA66C` | `0x800AB2D0` | 6 | 3172 | A5 | 0x8021E0E8 / 0x8021E164 |
