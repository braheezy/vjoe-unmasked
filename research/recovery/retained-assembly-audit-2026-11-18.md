# Retained assembly audit — 2026-11-18

Explicit project decision requested by the user: retain established hardware,
startup and register-contract assembly, separately from unfinished C work.
No source replacement, compiler setting, symbol or binary is changed.

## Scope and evidence

- `runtime/gpr`: both save/restore helpers use r11-based frames and interior
  `_savegpr_*` / `_restgpr_*` entry labels. Preserve their instruction-level ABI.
- `runtime/init`: retain the whole seven-function startup family. `__start`
  establishes r1/r2/r13 before ordinary execution; `fn_80003248` returns boot
  arguments in r3/r4; `fn_800032F4` initializes GQR0–7; `fn_80003328` initializes
  MSR/HID2, all FPRs and paired-single lanes/FPSCR; `fn_8000345C` holds LR in r31
  while starting processor/cache support. `fn_800032B4` and the empty
  `fn_80003458` remain with this coherent startup assembly family by project
  choice, not because they are impossible to express in C.
- `game/quantized_vertex_transform`: both functions have documented GQR6 and
  quantized paired-single semantics; see `research/regions/tiny-game-support/report.md`.
- Other entries come from the explicit hardware/register-contract exclusions in
  `research/runtime/factory/admission.json` and `research/sdk/factory/admission.json`.
  Existing C replacements take precedence and are never demoted.

Every newly accepted function's complete generated listing was checked against
its current symbol extent and the original DOL bytes. Original DOL SHA1:
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Per-function byte hashes below identify
that evidence. Missing display snippets were copied from those verified original
listings; they do not introduce C eligibility or alter the relink input.

Raw-word extent ambiguity (`fn_801B3D18`) is deliberately still unresolved.
Generated gap symbols are not counted as functions or accepted merely to improve
coverage. In particular, `runtime/init` includes 12 bytes of embedded zero data
at 0x8000331C–0x80003328: its seven retained functions account for 884 of the
896 section bytes. These data bytes remain outside function coverage rather
than being falsely counted as an eighth decompiled/retained function.

## Newly accepted functions

| Unit | Function | Bytes | Original bytes SHA-256 |
|---|---|---:|---|
| `runtime/debug_monitor_support` | `func_801B0340` | 120 | `bd993128a29eb7889e44cdde94968d1a1ce6670a8b63325dbbefdc1de9b91b1a` |
| `runtime/debug_monitor_support` | `fn_801B03B8` | 16 | `adb772b84296aec4dd42e4513a47b169b1193c9df1364353b0522a730a681c24` |
| `runtime/debug_monitor_support` | `fn_801B0780` | 236 | `b11e91f31be7da8c62e1520395a8c2803f2ae89f20db8238e854db192a883062` |
| `runtime/debug_monitor_support` | `fn_801B086C` | 40 | `4db58bdfc1575925f491ae3830649ca6759fb049c95b27c2f85b17ffe6e2f710` |
| `runtime/debug_monitor_support` | `func_801B0898` | 64 | `be9afe6498c0c5e21526ccf6022bf141714595947fcf1148094510bab6e66a1e` |
| `runtime/debug_monitor_support` | `func_801B08D8` | 64 | `4fe486dc4e2943d6667a46ca303ea53c7b90aa0ffbd09151b1fa639c160a8ba7` |
| `runtime/debug_monitor_support` | `func_801B0918` | 80 | `55ed278b038ae26dd9fbb561681d179ac61df9b206505fd92b68d30e8f34628a` |
| `runtime/debug_monitor_support` | `func_801B0968` | 156 | `d8217e7dd00bfddafd0c7bade7cc3f0ff6d7ffbe75a66c2dda98e323f7e80d33` |
| `runtime/debug_monitor_support` | `func_801B0A04` | 240 | `f98af23e68083db10b16092d7035a81597d67f06bb26cc808e264eaf5287011f` |
| `runtime/debug_monitor_support` | `func_801B0AF4` | 72 | `867c2eb78770c8ee6ccad552a26c2f518e792defca8e68eb1ae0e3373f1b95f9` |
| `runtime/debug_monitor_support` | `func_801B0B3C` | 160 | `42db52755c93d0d1022a72856d2b58603651d7238474cdf194cac506d51bf75a` |
| `runtime/debug_monitor_support` | `func_801B0BDC` | 296 | `386b4adeb23ff63864d2a883949a01af79f9f609e1b89a0465f709508f8a140f` |
| `runtime/debug_monitor_support` | `func_801B0D34` | 40 | `21067c3ad26cae6c9240b29dc7b87ff1b5ef16c09011c1cc871bc43a7bb67607` |
| `runtime/debug_monitor_support` | `func_801B0D88` | 196 | `6adc01ea1bd21db296e748f0b7ff7920d427d27169944ad319e4cc2f48877d16` |
| `runtime/debug_monitor_support` | `func_801B0E4C` | 88 | `60083bbad2143b29698251321779c1294a54b7913bd3fd01799f5d02d61abf9f` |
| `runtime/debug_monitor_support` | `fn_801B0ED4` | 216 | `8f7d09efd0f1d65f0e680fe3863595b2ea17afa41f3df55b56c4d8d331ab739d` |
| `runtime/debug_monitor_support` | `fn_801B0FAC` | 176 | `38168e3e545fa8cc26fb3c2da39fd3264308eb5cbb31ca12614b89a08e032354` |
| `runtime/debug_monitor_support` | `fn_801B105C` | 44 | `ed6f5d6468eaa95deb8edb1c1267c1295e34493b19f5eb72ef95c7ea5885f81d` |
| `runtime/debug_monitor_support` | `func_801B1088` | 100 | `cf0e716e907c9b55077510f4acbb50ad4d21e6c8f8413461cc4b7f741f5f218b` |
| `runtime/debug_monitor_support` | `func_801B10EC` | 68 | `a6a6f13179414a00ae982bf1b02a49b9a3b4d50323c996d2eda76ef547128785` |
| `runtime/debug_monitor_support` | `func_801B1130` | 448 | `cd08efe4564e111bd90a176273a7da7b2879d83d41ab1122f53843550ac1ede8` |
| `runtime/debug_monitor_support` | `fn_801B12F0` | 448 | `ecb6b436cdac9e6563032a0a96cfff0c50bdf6e30c17b535899a66c58e51dfe0` |
| `runtime/debug_monitor_support` | `fn_801B14B0` | 532 | `b0c02c5188f9f051c45cd2074ec496507d39bd492c16723f0c6c84aa0752209b` |
| `runtime/debug_monitor_support` | `func_801B1A9C` | 404 | `743d91987ebe9d04292ae067942bdd4e906334d4eafedc9500f0f1c0281ca2a8` |
| `runtime/debug_monitor_support` | `fn_801B1C30` | 24 | `7bd7f464f42cee036109eb253abe1414facbd6e2e12eb064825087067934ae91` |
| `runtime/debug_monitor_support` | `fn_801B1C48` | 28 | `022bf6daee9a8fcb8f216594939e9544e6044c6b8c265540b7d7c2dcd20b5cfd` |
| `runtime/debug_monitor_support` | `fn_801B1CBC` | 184 | `40adef48b28e137b14f3f190d1a9100ebc8c5924d7acc1e0231c4b94a6ccdc38` |
| `runtime/debug_monitor_support` | `func_801B1D84` | 296 | `686650aa2f85ea7937c60770f015ea4e1183b86ae83c916fa6bfdc670bdb49a6` |
| `runtime/debug_monitor_support` | `func_801B1EAC` | 300 | `56a15c51be812c93dc3e9471602654f4d80e53add395e5ff9ffb9acdff779930` |
| `runtime/debug_monitor_support` | `func_801B2010` | 920 | `d58e8a4467e4e4dd4247163b547c5ef9f47ded9a1ad6ccaa193eb4fe443e480c` |
| `runtime/debug_monitor_support` | `fn_801B23B0` | 512 | `b56767c14f2cc8706a4bd1772710b0efe8556db7982e7e31d2ed6dfed4b0c7fd` |
| `runtime/debug_monitor_support` | `func_801B3AB4` | 32 | `ae3e91210c577246b5aad53d3123aa880e34b77d663f7d10d9f3933e1a831548` |
| `runtime/debug_monitor_support` | `func_801B3AD4` | 36 | `f2fba4167b927fe91bad0335fc8a8ab8cac8f4bb3c575a674e51d91eb1e0428b` |
| `runtime/debug_monitor_support` | `fn_801B3C64` | 160 | `ce2b56dacccfb9037030b49696dbddc2f4239418f7c36df9c598d021ed4f26d7` |
| `dolphin/processor_os_startup` | `func_801BD618` | 8 | `9525674a8026401744bba68614e1dea4655093ed62cdb568a98574f057908fa4` |
| `dolphin/processor_os_startup` | `func_801BD620` | 8 | `d159b9c1f958da638d09cf0a3030cc82707d6bdf5f4f0b2738d4463ddf892d07` |
| `dolphin/processor_os_startup` | `func_801BD628` | 8 | `019ef0a25f76e3dc388ef40339f8d5032c52a9175fdf10b47e3f74e1f882f4e1` |
| `dolphin/processor_os_startup` | `func_801BD630` | 8 | `0716be168dabcdcbeb9e3c9075e08eab49608ca56e933ad47bef7e0c225db14d` |
| `dolphin/processor_os_startup` | `func_801BD638` | 8 | `3349d0bfe36355c04a26c64815f1a74b84e496fd4569897dafb16a4f4a447cec` |
| `dolphin/processor_os_startup` | `func_801BD640` | 8 | `ab1fd97c7f94fab60ba1005fda514cac689552ea5dcaf6e271a180adb0f32eac` |
| `dolphin/processor_os_startup` | `func_801BD650` | 8 | `1560a9543d41d35b61c288453bb0972cfd1359499e5fcc7ef1e2c52391fa12cb` |
| `dolphin/processor_os_startup` | `func_801BD658` | 20 | `f4b43fa59915634078204eae0ddf139031b1cf65049a8590fd3b1b0318de0d58` |
| `dolphin/processor_os_startup` | `func_801BD66C` | 8 | `cbaa9749f12ceb65805ce0006509634acade9f80ebc2ae008dce537d711d6314` |
| `dolphin/processor_os_startup` | `func_801BD674` | 8 | `0237d18f9dc1e62b50679e83e7450439330e0dba4a58224e9ccb2506dd4e53c6` |
| `dolphin/processor_os_startup` | `func_801BD67C` | 8 | `5aa2c1c07e2e2a930356a13dda51093fa1a55f881f9660d75bbadf840d5101e2` |
| `dolphin/processor_os_startup` | `func_801BD684` | 8 | `5119a324df6ee894ab0c95a5311d56c00622efc52a12cc88ce5ed9cf8fe377c1` |
| `dolphin/processor_os_startup` | `func_801BD68C` | 8 | `71c9a3e24c82ee289579ce908e25dc3f9a8181a226d0c3369e8085c9072f3d91` |
| `dolphin/processor_os_startup` | `func_801BD694` | 8 | `fee989f48c823834f3bfc59321ce7e001bea5d55c499a5fada637858a3192adc` |
| `dolphin/processor_os_startup` | `func_801BD69C` | 32 | `56f0744ab9ced9f2db697de1f7800f543da43a11e9740dc49f926241bbd0dc8b` |
| `dolphin/processor_os_startup` | `func_801BD6BC` | 40 | `b26f05edae9413a7258e96771ca7e1b262f2a0435e795bb907f594114d278721` |
| `dolphin/processor_os_startup` | `func_801BD6E4` | 8 | `3aab7bf4121c214ff068df6a3326e2a637f2abb7a40064fc0516847d629ff51a` |
| `dolphin/processor_os_startup` | `func_801BD6EC` | 8 | `90e4eba9f31aa2885c8f5ada6b3c5d6f694b9e54f362b8af02e12abde054b599` |
| `dolphin/processor_os_startup` | `func_801BD6F4` | 8 | `67fa43b7cdebc70d41db82010c290cea0385b707d272548f1545438cc79ea89e` |
| `dolphin/processor_os_startup` | `func_801BD724` | 8 | `3a6126d0086eb435cc6fd88862e12f7ff23f4d494b89f9ba8177b2adcfce8dab` |
| `dolphin/processor_os_startup` | `func_801BD72C` | 296 | `032b4e8d2b9b33b14d5aa7fec990a2e9dff773f2b449c09b9bfb439d29d130c2` |
| `dolphin/processor_os_startup` | `func_801BD648` | 8 | `7577c8f662ee24b9b8894da65ee531acf41c4da458f7674e1e89e9be0f767a52` |
| `dolphin/gx` | `fn_801EB60C` | 124 | `4cf46b05bd2955a18eb6ae453f3ce566d39b5502b677f97f99bb19a42556fcc5` |
| `dolphin/gx` | `fn_801EE044` | 80 | `cc6b4a890c58e6aa4b012c9af0b7d5ed7e6cc02f2a1d01c39379697a817e5e56` |
| `dolphin/gx` | `fn_801EE094` | 80 | `500c8bd32c56d620bbcd397a8f1f16108d323e63203ae8dbeff87df377410273` |
| `dolphin/gx` | `fn_801EE11C` | 180 | `e95c945ade5e22f9a4c07c5cf446df38f2f86fe56bf811b6f911ed238ba8a455` |
| `dolphin/os_exi` | `func_801BDDB8` | 640 | `1cfe036a91bc495615ae89af1fecd1affce0ac8f8e65390e81498af29cf1b4d0` |
| `dolphin/os_exi` | `fn_801BE038` | 36 | `16dceeac1e1a97db2baffbf4c4666b58c09a8e68a53568f5c0c96d6a1b22d617` |
| `dolphin/os_exi` | `fn_801BE090` | 156 | `7c8b77f0fd76fca10999d6a15c8617371429471cad0de77a5bf0e8fad2e03417` |
| `dolphin/os_exi` | `fn_801BE12C` | 88 | `93bf86e3255f468ec9f9c6dd51cb19eed57fbd4405c48e52ddaaf19c384be8b1` |
| `dolphin/os_exi` | `func_801BE184` | 84 | `d7d49f8b5eb024a647541338422adc11a9e83394487dce2b0fab53f6b6022a0b` |
| `dolphin/os_exi` | `fn_801BE878` | 80 | `e07176ed125f9fbf8f456093b1c6116e43c9ace63ed6fa029ee3887898a98ffd` |
| `dolphin/os_exi` | `func_801BEE8C` | 20 | `412e37a8a108a8797cbfb607f5a28e6878a676c836e10ad603aecc9ced1a4db0` |
| `dolphin/os_exi` | `func_801BEEA0` | 44 | `4f84050b94b4b2c17ad350c4a1a3eac215276b3af65d3fbc0d7b4bc615ff36a5` |
| `dolphin/os_exi` | `func_801BEECC` | 48 | `93cccdef2db2d4edd330b23e345500e30ae5ead17cfaea13e3c8ac963a39ab33` |
| `dolphin/os_exi` | `func_801BEEFC` | 48 | `18ef22fd876c32a67466e960df329bb94c9dadfa38bf622fc296ed027e174912` |
| `dolphin/os_exi` | `func_801BEF2C` | 44 | `609869ef211e15fd73610a3431bcdf99f1597d86ee3854f6bba65fd3b0b6d226` |
| `dolphin/os_exi` | `func_801BEF58` | 44 | `a7929eb21f752bcfe4a57ddaa40202556220e1d633448f8e100a662a807a5d10` |
| `dolphin/os_exi` | `func_801BEF84` | 52 | `5c0cb4f4df95f7fb600123d9052dc8dea26ad6a963dc0108ac7fbc388d76b975` |
| `dolphin/os_exi` | `func_801BEFB8` | 16 | `39b9a984c5b6e34e41be9debb420b45a14f102213a7c508f67e77dbfffd9d543` |
| `dolphin/os_exi` | `func_801BEFC8` | 20 | `5114a5b2b80d952418262456adca1c811390e09838bca51731160921e91550ac` |
| `dolphin/os_exi` | `func_801BEFDC` | 204 | `c47bc5494d5886ee2a8436ba477cc7b969baa7b0adda3ff3e52774bed932063d` |
| `dolphin/os_exi` | `func_801BF0E0` | 40 | `3fb12fb28a2043f1d3d4b4af3d7ae6310a60828d3ae86ddbf2c37865539106dd` |
| `dolphin/os_exi` | `func_801BF108` | 152 | `4f5db30c672ca055c03f482d85ed04c71c8593595fba24296c9c583886521952` |
| `dolphin/os_exi` | `func_801BF300` | 244 | `3355d2aa202a2fb3849bae1397b9a354b8611192a8fe0a42fd43bc93641df2a7` |
| `dolphin/os_exi` | `func_801BF3F4` | 292 | `c825336bd508f9d56b1f122453041d8f9b3908f7a662d4f03cc3d299aa4daeed` |
| `dolphin/os_exi` | `func_801BF518` | 296 | `f9ca2a0ec217c8f84583f4fdfc2f7c9345b0aa150e9d79c55f2aeaa8d767b5f7` |
| `dolphin/os_exi` | `func_801BF648` | 92 | `574f06429fe6a36a360f8d6010c7879996b2aa5c588dcc55ff4f25973e4dd51a` |
| `dolphin/os_exi` | `func_801BF6B0` | 128 | `5076f0fde2d065938e8f0b535ed2f71516e6923fe2b9c1a97ea2f853a2bcd713` |
| `dolphin/os_exi` | `func_801BF730` | 216 | `398d9c84c810015cfdb96852e5bce4a09534e37545ea30d2fa154910c11e23f3` |
| `dolphin/os_exi` | `fn_801BFB98` | 132 | `e2d08e7f49655934ed0f2f48fed8f8a96605e2e6e216c291a172c688ac5609b5` |
| `dolphin/os_exi` | `fn_801C0D3C` | 20 | `91253610f8caa4988f3df8595ccfc6e5eafaf0b6df1b302668555ab7d528b1bc` |
| `dolphin/os_exi` | `fn_801C0D50` | 20 | `fc3bb9e8a3a33462577b4b59ca6d5e07c3a146205838d416cf9b11972894aed6` |
| `dolphin/os_exi` | `fn_801C0D64` | 36 | `54db610a580003e2db23e460425f4662f4f4e7a4da3ae6f89a632df9e52b427a` |
| `dolphin/os_exi` | `fn_801C1558` | 80 | `b7bb604d068932d9cffa48f1b8dc74dc98e4966aaacef5663578c18ed430a7aa` |
| `dolphin/os_exi` | `fn_801C186C` | 128 | `cf5307b2bf2ebb9f29b2a1fa74971e981dc9378533f47dad0101f39e78d82de7` |
| `dolphin/os_exi` | `fn_801C18EC` | 128 | `ce2846d9f279361c550616c141344900a77a06ed61016dc6fc326ad396e7b836` |
| `dolphin/os_exi` | `fn_801C196C` | 24 | `e08f9cdc98e277e6bac6ee3d9ddf3333ed099873eff971f5de39634d3fb07eb1` |
| `dolphin/os_exi` | `fn_801C1B20` | 112 | `1ed974b7ebf54551bb41caadf5a14c0dab3717d8a96203f58e813aab1ef70eb4` |
| `dolphin/os_exi` | `fn_801C2D6C` | 32 | `645737e26b087a24f1993b8eb5da38794a01734303bbde0cfc1930e8c6261e5e` |
| `dolphin/os_exi` | `fn_801C2D8C` | 100 | `fb19218f1386e5626a0211d287d1d380da5316ad5a5edf7943decb21960881a3` |
| `dolphin/os_exi` | `fn_801C3FC0` | 24 | `47c7b4180d560222e0a882bbae6454020db5957d80d81e9e6b279ed80fe1bf28` |
| `dolphin/os_exi` | `fn_801C3FD8` | 8 | `7836ce7cf2facfcda9d887183c84a835cd71b6de5b52dede3efb27d086a23294` |
| `dolphin/os_exi` | `fn_801C47A8` | 16 | `cf33df734072f56d4ef034aa4171bf6c331b02c4ee4a818af74cd61969948883` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card` | `fn_801D6B30` | 400 | `9ae5881f501b40572e44c4eed864f484201494ede78f8056575b15c05cf96533` |
| `dolphin/si_dvd` | `fn_801C831C` | 16 | `8cce3c418030a1cefb4db6039d33a099368a983cd8a212b0ce9f8ecf352e4b40` |
| `dolphin/si_dvd` | `fn_801C8398` | 44 | `d078fb1f2cdaa888adea85f481b2cc0955142b11479a148a9e593be211b4aa15` |
| `dolphin/si_dvd` | `fn_801C83C4` | 204 | `3af582bc13433d416c5c1da1c7c5f4bfdb8ee81b38866271f77298fa991dce5a` |
| `dolphin/si_dvd` | `fn_801C8490` | 80 | `5ab87add7bc592efda02b74520eb58d3f68e00ccadba97b3e3dcb3892fb71a51` |
| `dolphin/si_dvd` | `fn_801C84E0` | 248 | `619aff730415a57f4337d133f8eb8710461266610bfe500ab12dfa9660c5d20c` |
| `dolphin/si_dvd` | `fn_801C8648` | 176 | `43989dd8a6474bebf7cf83860879420680f0457b2e8d0c9f37e380fead773d3f` |
| `dolphin/si_dvd` | `fn_801C86F8` | 52 | `9b156451bbcf6066a57356ec802410a296b228b18ec838c143e182f5b66c112e` |
| `dolphin/si_dvd` | `fn_801C872C` | 40 | `0e37d6e41ece13524913acdd2dab570b0ad06969b1ac81db97cf1d743910e5ee` |
| `dolphin/si_dvd` | `fn_801C8754` | 164 | `834df9cde42e3cad01a01ff92eb3dc9d9bcf9d76df802cc937daa5b94c5f0f87` |
| `dolphin/si_dvd` | `fn_801C8A50` | 84 | `0e86b49668bd9172bfd1256aa2842a4326032efab48cb6b8df58523a63992e78` |
| `dolphin/si_dvd` | `fn_801C8AA4` | 84 | `831561b9c18bf5233f08767cec93407f1c3816f570908000c04ab6be57d3f780` |
| `dolphin/si_dvd` | `fn_801C8C60` | 36 | `c7b35d4075874e063982faa1d7d086e5d5ec4d70aed2b56c619b5e440e18e1ab` |
| `dolphin/si_dvd` | `fn_801C8C84` | 36 | `5997a5a32c7df8eb2a03901039345f35a84f00b017545800218ef21bdbfaf81a` |
| `dolphin/si_dvd` | `fn_801C8CA8` | 28 | `e0fbf8bbb6f184d7b21d322b68975adca6dc652510963c83c95b9ceb63e0671d` |
| `dolphin/si_dvd` | `fn_801C8CC4` | 68 | `7e657df16994480537cd66c746c8ff2adfa802b9f3a9b16631482ef6ee6a3a25` |
| `dolphin/si_dvd` | `fn_801C8D08` | 68 | `6665ed88e0288db75e28a458bc80e621f3c47bcd9d3a2bc6be5d7fc171c46be5` |
| `dolphin/si_dvd` | `fn_801C8D4C` | 32 | `21d8847b36690065b014ea06619a08a1815c763f2e5e75d3f9a10ec905142ff0` |
| `dolphin/si_dvd` | `fn_801C8D6C` | 60 | `5628e2b0f92b5abb682884c6b2ca18d2286f3036053e283dbc44550998ee11a4` |
| `dolphin/si_dvd` | `fn_801C9174` | 76 | `92e59c923a865e692eecf6c8dae9ba824c12e9e006722dc3fadf159d9c9666aa` |
| `runtime/init` | `__start` | 328 | `9b87e0a0613be12f6031310198273f22586d0cb258e0e49940ac40d4c3c1fc86` |
| `runtime/init` | `fn_80003248` | 108 | `ed43d38104d1e5a7226939c7a85d12637cacbd03b98888690cdc97b02dedeabe` |
| `runtime/init` | `fn_800032B4` | 64 | `abd842031bd2ec3689af0b33e695167abed807e750f9fb19a27a488cd0de73e6` |
| `runtime/init` | `fn_800032F4` | 40 | `4e338f19ba4e35f24a5eeca179ef3cf8c546bb3a8bfdd83107887a924bcf4c3e` |
| `runtime/init` | `fn_80003328` | 304 | `8caaa9c739bfdf5af22cd56ef4310c1e54e9f53d32247aa66148e092a11bd5cc` |
| `runtime/init` | `fn_80003458` | 4 | `f332ea5b5437103cbb6f1508679da89eec9288ad775c96c439a17fccabe3de8e` |
| `runtime/init` | `fn_8000345C` | 36 | `19085b89c42bb1f9734e18f177bc7fc82c97bc247114d6bdad9e03b224d55622` |
| `game/quantized_vertex_transform` | `fn_801A5588` | 8 | `01a63cfb18bc80efa8d88a321bb8f1b7b0d856674fee6bec208961b3fdcf12ce` |
| `game/quantized_vertex_transform` | `fn_801A5590` | 76 | `10c5097e1cf2fda898d7fef525e0575fb05c8767128033448c29819d0cd3c03e` |
| `runtime/gpr` | `__save_gpr` | 76 | `be4d391b312c9d9c8d012f65c6e764d895972372f90444bc7fdb97562436ce65` |
| `runtime/gpr` | `__restore_gpr` | 76 | `b6e5626f632f9406eb5723ea13bad8417e24fd664f3a02b01dc1ad2c03b4c963` |

## Supplemental assembly adapters

The saved blocked investigations and original instructions establish these additional assembly-specific implementations. Direct hardware-register/context/stack contracts or stfiwx/carry-based arithmetic justify preserving their original assembly. This does not classify unrelated compiler mismatches as assembly.

| Function | Decision | Bytes | Original bytes SHA-256 |
|---|---|---:|---|
| `dolphin/os_exi/fn_801BE05C` | Absolute exception-vector branch (bla 0x60), not an ordinary C call/return entry. | 4 | `0c0eb8e5ac779259c7c419d01e6837fd0dd6ff2e79fa498176505f3ebbfc174b` |
| `dolphin/os_exi/func_801BF640` | Register-shuffling tail entry into the FPU context-save assembly routine; retain its r3-to-r5 adapter and branch contract. | 8 | `ea10eb2c60869671d23b0bc90b9e342e32f82b2135e12680a10f4309a9e03168` |
| `dolphin/os_exi/func_801BF808` | Returns the caller stack pointer directly from r1; retain the frameless register observation. | 8 | `0ab2171617ce228332e86b39ead8b43c35d074cb961f84388aa4b544baac5f34` |
| `dolphin/os_exi/func_801BF834` | Initializes CPU context using live r2/r13 and processor register state, then tail-branches to context support. | 188 | `a9492f9bf802d325eb4232c69711068dc2c21d90dac730e40bf6263cc3bfb54d` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D152C` | Handwritten callback stack switch saves and replaces r1, calls through LR and restores the original stack. | 88 | `b1e514d581793b2b3619c02a4c94651a6704823988e894efe9ccbcc666d07a9c` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D80F8` | Hardware-specific resampler with explicit addc/mcrxr carry transfer and stfiwx stores; preserve its arithmetic assembly. | 408 | `d0221b987abe3943d8a3822bf6746d0ad23d9acdd1c40ba39a93e60c9a13b14a` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8290` | Hardware-specific resampler with explicit addc/mcrxr carry transfer and six stfiwx stores; preserve its arithmetic assembly. | 492 | `38b14c8ea9ddc42bfaca7337f19d9e3c0c14ec5723cb31a5ae8015270a0c9520` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7AF0` | AXFX floating-point kernel with direct stfiwx stores and fused arithmetic; explicitly retain the hardware-specific original implementation. | 948 | `38e9ed8b78c0a2a171b2f12c6cce720d7af6fc309494b9cfb720b4d8461bf3ed` |
| `dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D96A4` | AXFX floating-point kernel with direct stfiwx stores and fused arithmetic; explicitly retain the hardware-specific original implementation, without claiming a proven historical source/compiler. | 1292 | `d21d4c67283e577184d31c0da92fb002c0d30077015c625b958082a4817979bc` |

## Outcome

138 additional functions accepted, bringing the project total to **172 retained assembly functions / 18,736 bytes**. All seven startup functions, both register-save/restore helpers and both quantized-vertex helpers are included. C coverage remains unchanged at 4,984 functions / 1,795,808 bytes. Retained assembly is included in handled coverage (88.6631%), independently of C source coverage (87.7476%).
