# Complete function map

All 141 extents and instruction bytes agree with the original DOL. The canonical address-based names are retained. Correspondences are research labels; no historical spelling is asserted solely from bytes.

`E`: fresh cached raw/resolved equality plus contextual identity. `P`: cached relocation-pattern equality plus semantic/call context, not a complete relocated match. `D`: donor semantics and observed calls/data, without exact compiled equality. `R`: reconstructed responsibility; proposed historical name remains a hypothesis. All are SDK; a C-looking body does not establish the ProDG game compiler.

| Canonical function | Start | End (exclusive) | Bytes | Correspondence / responsibility | Basis | PS instructions |
| --- | --- | --- | ---: | --- | --- | ---: |
| **dolphin/si_transfer_sampling** | 0x801C6B10 | 0x801C82AC | **6044** | **22 functions; factory deferred** | | |
| `fn_801C6B10` | `0x801C6B10` | `0x801C6E0C` | 764 | CompleteTransfer | P | 0 |
| `fn_801C6E0C` | `0x801C6E0C` | `0x801C7150` | 836 | SIInterruptHandler | D | 0 |
| `fn_801C7150` | `0x801C7150` | `0x801C71E8` | 152 | SIEnablePollingInterrupt | P | 0 |
| `fn_801C71E8` | `0x801C71E8` | `0x801C72B4` | 204 | SIRegisterPollingHandler | P | 0 |
| `fn_801C72B4` | `0x801C72B4` | `0x801C73A8` | 244 | SIUnregisterPollingHandler | P | 0 |
| `fn_801C73A8` | `0x801C73A8` | `0x801C745C` | 180 | SIInit | D | 0 |
| `fn_801C745C` | `0x801C745C` | `0x801C7668` | 524 | __SITransfer | P | 0 |
| `fn_801C7668` | `0x801C7668` | `0x801C76E4` | 124 | SIGetStatus | P | 0 |
| `fn_801C76E4` | `0x801C76E4` | `0x801C76F8` | 20 | SISetCommand | E | 0 |
| `fn_801C76F8` | `0x801C76F8` | `0x801C7708` | 16 | SITransferCommands | E | 0 |
| `fn_801C7708` | `0x801C7708` | `0x801C7774` | 108 | SISetXY | P | 0 |
| `fn_801C7774` | `0x801C7774` | `0x801C7810` | 156 | SIEnablePolling | P | 0 |
| `fn_801C7810` | `0x801C7810` | `0x801C787C` | 108 | SIDisablePolling | P | 0 |
| `fn_801C787C` | `0x801C787C` | `0x801C7950` | 212 | SIGetResponseRaw | P | 0 |
| `fn_801C7950` | `0x801C7950` | `0x801C7A14` | 196 | SIGetResponse | P | 0 |
| `fn_801C7A14` | `0x801C7A14` | `0x801C7AA0` | 140 | AlarmHandler (SI) | P | 0 |
| `fn_801C7AA0` | `0x801C7AA0` | `0x801C7C0C` | 364 | SITransfer | P | 0 |
| `fn_801C7C0C` | `0x801C7C0C` | `0x801C7EA4` | 664 | GetTypeCallback | D | 0 |
| `fn_801C7EA4` | `0x801C7EA4` | `0x801C8068` | 452 | SIGetType | D | 0 |
| `fn_801C8068` | `0x801C8068` | `0x801C81A4` | 316 | SIGetTypeAsync | P | 0 |
| `fn_801C81A4` | `0x801C81A4` | `0x801C8288` | 228 | SISetSamplingRate | D | 0 |
| `fn_801C8288` | `0x801C8288` | `0x801C82AC` | 36 | SIRefreshSamplingRate | D | 0 |
| **dolphin/db** | 0x801C82AC | 0x801C8398 | **236** | **5 functions; factory deferred** | | |
| `fn_801C82AC` | `0x801C82AC` | `0x801C82D4` | 40 | DBInit | D | 0 |
| `fn_801C82D4` | `0x801C82D4` | `0x801C831C` | 72 | __DBExceptionDestinationAux | P | 0 |
| `fn_801C831C` | `0x801C831C` | `0x801C832C` | 16 | __DBExceptionDestination | P | 0 |
| `fn_801C832C` | `0x801C832C` | `0x801C8348` | 28 | __DBIsExceptionMarked | D | 0 |
| `fn_801C8348` | `0x801C8348` | `0x801C8398` | 80 | DBPrintf (context disambiguates identical DSP stub) | E | 0 |
| **dolphin/mtx** | 0x801C8398 | 0x801C91C0 | **3624** | **25 functions; factory deferred** | | |
| `fn_801C8398` | `0x801C8398` | `0x801C83C4` | 44 | PSMTXIdentity | D | 8 |
| `fn_801C83C4` | `0x801C83C4` | `0x801C8490` | 204 | PSMTXConcat | P | 40 |
| `fn_801C8490` | `0x801C8490` | `0x801C84E0` | 80 | PSMTXTranspose | D | 15 |
| `fn_801C84E0` | `0x801C84E0` | `0x801C85D8` | 248 | PSMTXInverse | E | 53 |
| `fn_801C85D8` | `0x801C85D8` | `0x801C8648` | 112 | PSMTXRotRad / C_MTXRotRad wrapper (source spelling unresolved) | P | 0 |
| `fn_801C8648` | `0x801C8648` | `0x801C86F8` | 176 | PSMTXRotTrig | D | 29 |
| `fn_801C86F8` | `0x801C86F8` | `0x801C872C` | 52 | PSMTXTrans | D | 2 |
| `fn_801C872C` | `0x801C872C` | `0x801C8754` | 40 | PSMTXTransApply | D | 4 |
| `fn_801C8754` | `0x801C8754` | `0x801C87F8` | 164 | PSMTXScale | D | 35 |
| `fn_801C87F8` | `0x801C87F8` | `0x801C8984` | 396 | C_MTXLookAt | P | 0 |
| `fn_801C8984` | `0x801C8984` | `0x801C8A50` | 204 | C_MTXLightPerspective | D | 0 |
| `fn_801C8A50` | `0x801C8A50` | `0x801C8AA4` | 84 | PSMTXMultVec | E | 20 |
| `fn_801C8AA4` | `0x801C8AA4` | `0x801C8AF8` | 84 | PSMTXMultVecSR | E | 20 |
| `fn_801C8AF8` | `0x801C8AF8` | `0x801C8BC8` | 208 | C_MTXPerspective | D | 0 |
| `fn_801C8BC8` | `0x801C8BC8` | `0x801C8C60` | 152 | C_MTXOrtho | D | 0 |
| `fn_801C8C60` | `0x801C8C60` | `0x801C8C84` | 36 | PSVECAdd | E | 8 |
| `fn_801C8C84` | `0x801C8C84` | `0x801C8CA8` | 36 | PSVECSubtract | E | 8 |
| `fn_801C8CA8` | `0x801C8CA8` | `0x801C8CC4` | 28 | PSVECScale | E | 6 |
| `fn_801C8CC4` | `0x801C8CC4` | `0x801C8D08` | 68 | PSVECNormalize | D | 9 |
| `fn_801C8D08` | `0x801C8D08` | `0x801C8D4C` | 68 | PSVECMag | D | 4 |
| `fn_801C8D4C` | `0x801C8D4C` | `0x801C8D6C` | 32 | PSVECDotProduct | E | 7 |
| `fn_801C8D6C` | `0x801C8D6C` | `0x801C8DA8` | 60 | PSVECCrossProduct | E | 12 |
| `fn_801C8DA8` | `0x801C8DA8` | `0x801C9000` | 600 | rotation matrix to quaternion (C_QUATMtx hypothesis) | R | 0 |
| `fn_801C9000` | `0x801C9000` | `0x801C9174` | 372 | C_QUATSlerp | D | 0 |
| `fn_801C9174` | `0x801C9174` | `0x801C91C0` | 76 | 3x4 to 4x3 matrix reorder (PSMTXReorder hypothesis) | R | 18 |
| **dolphin/dvd** | 0x801C91C0 | 0x801CD68C | **17612** | **88 functions; factory deferred** | | |
| `fn_801C91C0` | `0x801C91C0` | `0x801C91F8` | 56 | __DVDFSInit | D | 0 |
| `fn_801C91F8` | `0x801C91F8` | `0x801C94EC` | 756 | DVDConvertPathToEntrynum | D | 0 |
| `fn_801C94EC` | `0x801C94EC` | `0x801C9560` | 116 | DVDFastOpen | D | 0 |
| `fn_801C9560` | `0x801C9560` | `0x801C9628` | 200 | DVDOpen | D | 0 |
| `fn_801C9628` | `0x801C9628` | `0x801C964C` | 36 | DVDClose | P | 0 |
| `fn_801C964C` | `0x801C964C` | `0x801C97AC` | 352 | entryToPath (recursive, myStrncpy inlined) | D | 0 |
| `fn_801C97AC` | `0x801C97AC` | `0x801C9870` | 196 | DVDGetCurrentDir (entry-to-path wrapper inlined) | D | 0 |
| `fn_801C9870` | `0x801C9870` | `0x801C9930` | 192 | DVDReadAsyncPrio | D | 0 |
| `fn_801C9930` | `0x801C9930` | `0x801C9960` | 48 | cbForReadAsync (other donor callback bodies identical) | E | 0 |
| `fn_801C9960` | `0x801C9960` | `0x801C996C` | 12 | DVDGetFSTLocation | D | 0 |
| `fn_801C996C` | `0x801C996C` | `0x801C9970` | 4 | defaultOptionalCommandChecker (pointer-use identity) | D | 0 |
| `fn_801C9970` | `0x801C9970` | `0x801C9A3C` | 204 | DVDInit | D | 0 |
| `fn_801C9A3C` | `0x801C9A3C` | `0x801C9AD0` | 148 | stateReadingFST | D | 0 |
| `fn_801C9AD0` | `0x801C9AD0` | `0x801C9B5C` | 140 | cbForStateReadingFST | D | 0 |
| `fn_801C9B5C` | `0x801C9B5C` | `0x801C9C08` | 172 | cbForStateError | D | 0 |
| `fn_801C9C08` | `0x801C9C08` | `0x801C9C3C` | 52 | stateTimeout | P | 0 |
| `fn_801C9C3C` | `0x801C9C3C` | `0x801C9C64` | 40 | stateGettingError | P | 0 |
| `fn_801C9C64` | `0x801C9C64` | `0x801C9D18` | 180 | CategorizeError | D | 0 |
| `fn_801C9D18` | `0x801C9D18` | `0x801C9FAC` | 660 | cbForStateGettingError | D | 0 |
| `fn_801C9FAC` | `0x801C9FAC` | `0x801CA014` | 104 | cbForUnrecoveredError | D | 0 |
| `fn_801CA014` | `0x801CA014` | `0x801CA0AC` | 152 | cbForUnrecoveredErrorRetry | D | 0 |
| `fn_801CA0AC` | `0x801CA0AC` | `0x801CA0D4` | 40 | stateGoToRetry | P | 0 |
| `fn_801CA0D4` | `0x801CA0D4` | `0x801CA22C` | 344 | cbForStateGoToRetry | D | 0 |
| `fn_801CA22C` | `0x801CA22C` | `0x801CA30C` | 224 | stateCheckID | D | 0 |
| `fn_801CA30C` | `0x801CA30C` | `0x801CA340` | 52 | stateCheckID3 | D | 0 |
| `fn_801CA340` | `0x801CA340` | `0x801CA374` | 52 | stateCheckID2a | D | 0 |
| `fn_801CA374` | `0x801CA374` | `0x801CA3E8` | 116 | cbForStateCheckID2a | D | 0 |
| `fn_801CA3E8` | `0x801CA3E8` | `0x801CA420` | 56 | stateCheckID2 | P | 0 |
| `fn_801CA420` | `0x801CA420` | `0x801CA534` | 276 | cbForStateCheckID1 | D | 0 |
| `fn_801CA534` | `0x801CA534` | `0x801CA618` | 228 | cbForStateCheckID2 | D | 0 |
| `fn_801CA618` | `0x801CA618` | `0x801CA714` | 252 | cbForStateCheckID3 | D | 0 |
| `fn_801CA714` | `0x801CA714` | `0x801CA758` | 68 | AlarmHandler (DVD reset/cover) | D | 0 |
| `fn_801CA758` | `0x801CA758` | `0x801CA824` | 204 | stateCoverClosed | D | 0 |
| `fn_801CA824` | `0x801CA824` | `0x801CA854` | 48 | stateCoverClosed_CMD | P | 0 |
| `fn_801CA854` | `0x801CA854` | `0x801CA8C4` | 112 | cbForStateCoverClosed | D | 0 |
| `fn_801CA8C4` | `0x801CA8C4` | `0x801CA8EC` | 40 | stateMotorStopped | P | 0 |
| `fn_801CA8EC` | `0x801CA8EC` | `0x801CA9D0` | 228 | cbForStateMotorStopped (cover-state logic inlined) | D | 0 |
| `fn_801CA9D0` | `0x801CA9D0` | `0x801CAC00` | 560 | stateReady | D | 0 |
| `fn_801CAC00` | `0x801CAC00` | `0x801CAF20` | 800 | stateBusy | D | 0 |
| `fn_801CAF20` | `0x801CAF20` | `0x801CB558` | 1592 | cbForStateBusy | D | 0 |
| `fn_801CB558` | `0x801CB558` | `0x801CB634` | 220 | DVDReadAbsAsyncPrio | D | 0 |
| `fn_801CB634` | `0x801CB634` | `0x801CB704` | 208 | DVDReadAbsAsyncForBS | D | 0 |
| `fn_801CB704` | `0x801CB704` | `0x801CB7D8` | 212 | DVDReadDiskID | D | 0 |
| `fn_801CB7D8` | `0x801CB7D8` | `0x801CB894` | 188 | DVDCancelStreamAsync | D | 0 |
| `fn_801CB894` | `0x801CB894` | `0x801CB964` | 208 | DVDInquiryAsync | D | 0 |
| `fn_801CB964` | `0x801CB964` | `0x801CB9A8` | 68 | DVDReset | D | 0 |
| `fn_801CB9A8` | `0x801CB9A8` | `0x801CB9F4` | 76 | DVDGetCommandBlockStatus | E | 0 |
| `fn_801CB9F4` | `0x801CB9F4` | `0x801CBAA0` | 172 | DVDGetDriveStatus | D | 0 |
| `fn_801CBAA0` | `0x801CBAA0` | `0x801CBAB0` | 16 | DVDSetAutoInvalidation | D | 0 |
| `fn_801CBAB0` | `0x801CBAB0` | `0x801CBB00` | 80 | DVDResume | D | 0 |
| `fn_801CBB00` | `0x801CBB00` | `0x801CBD7C` | 636 | DVDCancelAsync | D | 0 |
| `fn_801CBD7C` | `0x801CBD7C` | `0x801CBE28` | 172 | DVDCancel | D | 0 |
| `fn_801CBE28` | `0x801CBE28` | `0x801CBE4C` | 36 | cbForCancelSync | D | 0 |
| `fn_801CBE4C` | `0x801CBE4C` | `0x801CBF38` | 236 | DVDCancelAllAsync | D | 0 |
| `fn_801CBF38` | `0x801CBF38` | `0x801CBF40` | 8 | DVDGetCurrentDiskID | E | 0 |
| `fn_801CBF40` | `0x801CBF40` | `0x801CC038` | 248 | DVDCheckDisk | D | 0 |
| `fn_801CC038` | `0x801CC038` | `0x801CC154` | 284 | __DVDPrepareResetAsync | D | 0 |
| `fn_801CC154` | `0x801CC154` | `0x801CC18C` | 56 | __DVDClearWaitingQueue | P | 0 |
| `fn_801CC18C` | `0x801CC18C` | `0x801CC1F4` | 104 | __DVDPushWaitingQueue | P | 0 |
| `fn_801CC1F4` | `0x801CC1F4` | `0x801CC294` | 160 | __DVDPopWaitingQueue | P | 0 |
| `fn_801CC294` | `0x801CC294` | `0x801CC2EC` | 88 | __DVDCheckWaitingQueue | P | 0 |
| `fn_801CC2EC` | `0x801CC2EC` | `0x801CC34C` | 96 | __DVDDequeueWaitingQueue | E | 0 |
| `fn_801CC34C` | `0x801CC34C` | `0x801CC468` | 284 | ErrorCode2Num | P | 0 |
| `fn_801CC468` | `0x801CC468` | `0x801CC4E4` | 124 | __DVDStoreErrorCode | P | 0 |
| `fn_801CC4E4` | `0x801CC4E4` | `0x801CC5DC` | 248 | DVDCompareDiskID | P | 0 |
| `fn_801CC5DC` | `0x801CC5DC` | `0x801CC60C` | 48 | __DVDPrintFatalMessage | D | 0 |
| `fn_801CC60C` | `0x801CC60C` | `0x801CC6E4` | 216 | cb (fstload) | D | 0 |
| `fn_801CC6E4` | `0x801CC6E4` | `0x801CC84C` | 360 | __fstLoad | D | 0 |
| `fn_801CC84C` | `0x801CC84C` | `0x801CC88C` | 64 | __DVDInitWA | D | 0 |
| `fn_801CC88C` | `0x801CC88C` | `0x801CCB6C` | 736 | __DVDInterruptHandler | D | 0 |
| `fn_801CCB6C` | `0x801CCB6C` | `0x801CCBF0` | 132 | AlarmHandler (DVD workaround; ProcessNextCommand inlined) | D | 0 |
| `fn_801CCBF0` | `0x801CCBF0` | `0x801CCC60` | 112 | AlarmHandlerForTimeout | D | 0 |
| `fn_801CCC60` | `0x801CCC60` | `0x801CCD70` | 272 | Read (DVD low-level DMA) | D | 0 |
| `fn_801CCD70` | `0x801CCD70` | `0x801CCDF0` | 128 | SeekTwiceBeforeRead | D | 0 |
| `fn_801CCDF0` | `0x801CCDF0` | `0x801CD088` | 664 | DVDLowRead | D | 0 |
| `fn_801CD088` | `0x801CD088` | `0x801CD11C` | 148 | DVDLowSeek | D | 0 |
| `fn_801CD11C` | `0x801CD11C` | `0x801CD148` | 44 | DVDLowWaitCoverClose | D | 0 |
| `fn_801CD148` | `0x801CD148` | `0x801CD1EC` | 164 | DVDLowReadDiskID | D | 0 |
| `fn_801CD1EC` | `0x801CD1EC` | `0x801CD278` | 140 | DVDLowStopMotor | D | 0 |
| `fn_801CD278` | `0x801CD278` | `0x801CD304` | 140 | DVDLowRequestError | D | 0 |
| `fn_801CD304` | `0x801CD304` | `0x801CD3A0` | 156 | DVDLowInquiry | D | 0 |
| `fn_801CD3A0` | `0x801CD3A0` | `0x801CD438` | 152 | DVDLowAudioStream | D | 0 |
| `fn_801CD438` | `0x801CD438` | `0x801CD4C4` | 140 | DVDLowRequestAudioStatus | D | 0 |
| `fn_801CD4C4` | `0x801CD4C4` | `0x801CD560` | 156 | DVDLowAudioBufferConfig | D | 0 |
| `fn_801CD560` | `0x801CD560` | `0x801CD61C` | 188 | DVDLowReset | D | 0 |
| `fn_801CD61C` | `0x801CD61C` | `0x801CD630` | 20 | DVDLowBreak | D | 0 |
| `fn_801CD630` | `0x801CD630` | `0x801CD648` | 24 | DVDLowClearCallback | D | 0 |
| `fn_801CD648` | `0x801CD648` | `0x801CD68C` | 68 | __DVDLowSetWAType | D | 0 |
| **dolphin/vi_retrace_front** | 0x801CD68C | 0x801CD8BC | **560** | **1 functions; factory deferred** | | |
| `fn_801CD68C` | `0x801CD68C` | `0x801CD8BC` | 560 | __VIRetraceHandler | D | 0 |
