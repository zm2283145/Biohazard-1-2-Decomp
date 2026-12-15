# Copy in insdnas

**You are in:** [start](../../../README.md) > [libraries](../../..) > [rsa](../..) > [rcom](..) > **copy in insdnas**

**This folder:** The copy of this library that is built into the disc check installer (File 2).

Built into the disc check installer (File 2). Only File 2 has it, so these files are for that game alone, with or without an ending.

## Files here

| File | Game | Functions |
|---|---|---|
| [a_encdec.c](a_encdec.c) | File 2 only | `ASN_Decode`, `ASN_DecodeX`, `ASN_DecodeAny`, `_A_DecodeElement`, `_A_DecodeType` and 11 more |
| [a_misc.c](a_misc.c) | File 2 only | `A_IntegerBits` |
| [a_modular_ops.c](a_modular_ops.c) | File 2 only | `A_SetModularOperations` |
| [a_stream.c](a_stream.c) | File 2 only | `_A_FlushStreamFlushExtended` |
| [ah.c](ah.c) | File 2 only | `AHFeedbackCipherConstructor`, `AHFeedbackCipherDestructor`, `AHFeedbackCipherGetBlockLen`, `AHFeedbackCipherEncryptInit`, `AHFeedbackCipherDecryptInit` and 5 more |
| [ah_choose.c](ah_choose.c) | File 2 only | `AHChooseBlockCryptorConstructor`, `AHChooseBlockCryptorDestructor`, `AHChooseBlockCryptorGetBlockLen`, `AHChooseBlockCryptorEncryptInit`, `AHChooseBlockCryptorDecryptInit` and 18 more |
| [ah_chooseenc.c](ah_chooseenc.c) | File 2 only | `AHChooseEncryptConstructor2`, `AHChooseEncryptDestructor`, `AHChooseEncryptGetBlockLen`, `AHChooseEncryptEncryptInit`, `AHChooseEncryptDecryptInit` and 10 more |
| [ah_rsaenc.c](ah_rsaenc.c) | File 2 only | `AH_RSAEncryptionConstructor1`, `AH_RSAEncryptionDestructor`, `AH_RSAEncryptionGetBlockLen`, `AH_RSAEncryptionEncryptInit`, `AH_RSAEncryptionDecryptInit` and 6 more |
| [ah_rsapub.c](ah_rsapub.c) | File 2 only | `AH_RSAEncrypPublicConstructor`, `AHRsaPkcsPad`, `AHRsaPkcsUnpad` |
| [asn.c](asn.c) | File 2 only | `ASN_AddElement`, `ASN_AddElementPointer`, `ASN_GetSubTemplate`, `ASN_IsPrintableString`, `_A_GetElementEntryCount` and 8 more |
| [asn_alloc.c](asn_alloc.c) | File 2 only | `ASN_EncodeAlloc`, `ASN_EncodeAllocX`, `ASN_AllocStreamConstructor`, `ASN_AllocStreamWrite` |
| [asn_stream.c](asn_stream.c) | File 2 only | `ASN_FlushStreamConstructor`, `ASN_FlushStreamDestructor`, `ASN_EncodeToStream`, `ASN_EncodeToStreamX`, `ASN_DecodeFromStream` and 1 more |
| [ber_wrappers_f2.c](ber_wrappers_f2.c) | File 2 only | `__attribute__`, `func_006B7DA8`, `func_006B7DC8`, `func_006B7DE8`, `func_006B7E08` and 17 more |
| [bsafe_ai.c](bsafe_ai.c) | File 2 only | `AI_FeedbackCipher`, `AITFeedbackCipherAddInfo`, `AIFeedbackCipherNewHandler` |
| [bsafe_ai_aes.c](bsafe_ai_aes.c) | File 2 only | `AI_AES_ECB`, `AI_AES128_ECB`, `AI_AES192_ECB`, `AI_AES256_ECB`, `AIT_AESAddInfo` and 1 more |
| [bsafe_ai_cbc.c](bsafe_ai_cbc.c) | File 2 only | `AI_CBC`, `AIT_CBCAddInfo` |
| [bsafe_ai_cbc_iv8.c](bsafe_ai_cbc_iv8.c) | File 2 only | `AI_CBC_IV8`, `AIT_CBC_IV8AddInfo` |
| [bsafe_ai_cfb.c](bsafe_ai_cfb.c) | File 2 only | `AI_CFB`, `AIT_CFBAddInfo` |
| [bsafe_ai_choose_null.c](bsafe_ai_choose_null.c) | File 2 only | `AITChooseEncryptNewHandler`, `AITNullAddInfo` |
| [bsafe_ai_ecaccel.c](bsafe_ai_ecaccel.c) | File 2 only | `AI_ECAcceleratorTable`, `AIT_ECAcceleratorTableAddInfo` |
| [bsafe_ai_ecb.c](bsafe_ai_ecb.c) | File 2 only | `AI_ECB`, `AIT4ByteAddInfo` |
| [bsafe_ai_gencrypt.c](bsafe_ai_gencrypt.c) | File 2 only | `AI_GenericCrypt`, `AIT_GenericCryptAddInfo` |
| [bsafe_ai_pkcs_rsapub.c](bsafe_ai_pkcs_rsapub.c) | File 2 only | `AI_PKCS_RSAPublic`, `AIT_PKCS_RSAPublicNewHandler` |
| [bsafe_ai_rc2.c](bsafe_ai_rc2.c) | File 2 only | `AI_RC2`, `AIT_RC2AddInfo` |
| [bsafe_ai_rc6.c](bsafe_ai_rc6.c) | File 2 only | `AI_RC6`, `AIT_RC6AddInfo` |
| [bsafe_ai_reset_iv.c](bsafe_ai_reset_iv.c) | File 2 only | `AI_RESET_IV`, `AIT_RESET_IVAddInfo` |
| [bsafe_alg.c](bsafe_alg.c) | File 2 only | `B_CreateAlgorithmObject`, `B_GetExtendedErrorInfo`, `B_ExtendedErrorDestructor`, `B_ExtendedErrorConstructor`, `B_DestroyAlgorithmObject` and 4 more |
| [bsafe_algobj.c](bsafe_algobj.c) | File 2 only | `B_AlgorithmConstructor`, `B_AlgorithmDestructor`, `B_AlgorithmCheckType`, `B_AlgorithmCheckTypeAndInitFlag`, `B_AlgorithmSetInfo` and 1 more |
| [bsafe_am_desdec.c](bsafe_am_desdec.c) | File 2 only | `DESDecryptQuery`, `DESDecryptSetup`, `DESDecryptBlock`, `DESDecryptRestart`, `DESDecryptBlockLen` |
| [bsafe_am_desededec.c](bsafe_am_desededec.c) | File 2 only | `DESEDEDecryptQuery`, `DESEDEDecryptSetup`, `DESEDEDecryptBlock`, `DESEDEDecryptRestart`, `DESEDEDecryptBlockLen` |
| [bsafe_am_desedeenc.c](bsafe_am_desedeenc.c) | File 2 only | `DESEDEEncryptQuery`, `DESEDEEncryptSetup`, `DESEDEEncryptBlock`, `DESEDEEncryptRestart`, `DESEDEEncryptBlockLen` |
| [bsafe_am_desenc.c](bsafe_am_desenc.c) | File 2 only | `DESEncryptQuery`, `DESEncryptSetup`, `DESEncryptBlock`, `DESEncryptRestart`, `DESEncryptBlockLen` |
| [bsafe_am_ecb.c](bsafe_am_ecb.c) | File 2 only | `ECBQuery`, `ECBInit`, `ECBEncryptUpdate`, `ECBDecryptUpdate`, `ECBFinal` and 4 more |
| [bsafe_am_rc6dec.c](bsafe_am_rc6dec.c) | File 2 only | `RC6DecryptQuery`, `RC6DecryptInit`, `RC6DecryptOp`, `RC6DecryptRestart`, `RC6DecryptBlockLen` |
| [bsafe_am_rc6enc.c](bsafe_am_rc6enc.c) | File 2 only | `RC6EncryptQuery`, `RC6EncryptInit`, `RC6EncryptOp`, `RC6EncryptRestart`, `RC6EncryptBlockLen` |
| [bsafe_am_rsa.c](bsafe_am_rsa.c) | File 2 only | `PKCSRSAQuery`, `PKCSRSAInit`, `PKCSRSAUpdate`, `PKCSRSAFinal`, `PKCSRSAOutputLen` and 2 more |
| [bsafe_cbc.c](bsafe_cbc.c) | File 2 only | `CBCQuery`, `CBCInit`, `CBCEncryptUpdate`, `CBCDecryptUpdate`, `CBCFinal` and 4 more |
| [bsafe_encdec.c](bsafe_encdec.c) | File 2 only | `B_EncryptInit`, `B_EncryptUpdate`, `B_EncryptFinal`, `B_DecryptInit`, `B_DecryptUpdate` and 1 more |
| [bsafe_hwchooser.c](bsafe_hwchooser.c) | File 2 only | `B_DestroyHardwareChooser`, `SetDeviceName`, `B_GetDevice` |
| [bsafe_infocache.c](bsafe_infocache.c) | File 2 only | `B_InfoCacheConstructor`, `B_InfoCacheAddInfo`, `B_InfoCacheFindInfo`, `B_InfoCacheReset` |
| [bsafe_item_equal.c](bsafe_item_equal.c) | File 2 only | `B_ItemEqual` |
| [bsafe_key.c](bsafe_key.c) | File 2 only | `B_CreateKeyObject`, `B_GetKeyExtendedErrorInfo`, `B_DestroyKeyObject`, `B_SetKeyInfo`, `B_GetKeyInfo` and 1 more |
| [bsafe_keyinfo.c](bsafe_keyinfo.c) | File 2 only | `B_KeySetInfo`, `B_KeyGetInfo`, `B_KeyAddItemInfo`, `B_IntegerBits` |
| [bsafe_mempool.c](bsafe_mempool.c) | File 2 only | `B_MemoryPoolConstructor`, `B_MemoryPoolDestructor`, `B_MemoryPoolReset`, `B_MemoryPoolAlloc`, `B_MemoryPoolAllocAndCopy` and 5 more |
| [bsafe_misc_f2.c](bsafe_misc_f2.c) | File 2 only | `func_006C4A08`, `func_006C4D50`, `U_MemPoolDestroy`, `func_006C47E8`, `func_006C4968` and 3 more |
| [bsafe_platform_f2.c](bsafe_platform_f2.c) | File 2 only | `T_memset`, `T_memcpy`, `T_memcmp`, `func_006D3688`, `func_006D4F30` and 1 more |
| [bsafe_resize.c](bsafe_resize.c) | File 2 only | `ResizeContextConstructor`, `ResizeContextDestructor`, `ResizeContextMakeNewContext` |
| [bsafe_thunks_f2.c](bsafe_thunks_f2.c) | File 2 only | `func_006C97A0`, `func_006C97B8`, `func_006D40D8`, `func_006D4158`, `func_006D4840` and 31 more |
| [cmp.c](cmp.c) | File 2 only | `CMP_SwapContents`, `CMP_Move`, `CMP_Compare`, `CMP_Add`, `CMP_AddCMPWord` and 6 more |
| [cmp_a2.c](cmp_a2.c) | File 2 only | `CMP_OctetStringToCMPInt`, `CMP_CMPIntToFixedLenOctetStr`, `CMP_CMPIntToOctetString`, `CMP_CMPWordToCMPInt`, `CMP_PowerOfTwo` |
| [cmp_addinplace.c](cmp_addinplace.c) | File 2 only | `CMP_AddInPlace` |
| [cmp_div.c](cmp_div.c) | File 2 only | `CMP_Multiply`, `CMP_Divide`, `CMP_ModularReduce`, `CMP_AppendWord`, `CMP_EstimateMSWQuotient` and 8 more |
| [cmp_modexp.c](cmp_modexp.c) | File 2 only | `CMP_ModExp`, `CMP_ModExpPrecomp1`, `CMP_ModExpPrecomp2`, `CMP_ModExpCRT`, `CMP_ModExpMultiPrimeCRT` and 5 more |
| [cmp_modular.c](cmp_modular.c) | File 2 only | `CMP_ModAdd`, `CMP_ModSubtract`, `CMP_ModMultiply`, `CMP_ModInvert` |
| [cmp_mont.c](cmp_mont.c) | File 2 only | `CMP_ConvertToMont`, `CMP_ConvertFromMont`, `CMP_ComputeMontCoeff`, `CMP_MontSquare`, `CMP_MontProduct` |
| [cmp_realloc.c](cmp_realloc.c) | File 2 only | `CMP_Constructor`, `CMP_Destructor`, `CMP_realloc`, `CMP_reallocNoCopy`, `CMP_free` |
| [cmp_shl.c](cmp_shl.c) | File 2 only | `CMP_SubtractInPlace`, `CMP_SubtractSigned`, `CMP_ShiftLeftByCMPWords`, `CMP_ShiftLeftByBits`, `CMP_ShiftRightByCMPWords` and 7 more |
| [func_00BBBC80_f2.c](func_00BBBC80_f2.c) | File 2 only | `func_006B1C88` |
| [func_00BBBC80_1_f2.c](func_00BBBC80_1_f2.c) | File 2 only | `func_006CFF78` |
| [func_00BBBC80_2_f2.c](func_00BBBC80_2_f2.c) | File 2 only | `func_006D7AB8` |
| [func_00BE8B08_f2.c](func_00BE8B08_f2.c) | File 2 only | `func_006B85C8` |
| [func_00BE8CA0_f2.c](func_00BE8CA0_f2.c) | File 2 only | `func_006B8760` |
| [func_00BE8CE8_f2.c](func_00BE8CE8_f2.c) | File 2 only | `func_006B87A8` |
| [func_00BE8D50_f2.c](func_00BE8D50_f2.c) | File 2 only | `func_006B8810` |
| [func_00BE8DA8_f2.c](func_00BE8DA8_f2.c) | File 2 only | `func_006B8868` |
| [func_00BE8E20_f2.c](func_00BE8E20_f2.c) | File 2 only | `func_006B88E0` |
| [func_00BE41A8_f2.c](func_00BE41A8_f2.c) | File 2 only | `func_006B3A38` |
| [func_00BE4118_f2.c](func_00BE4118_f2.c) | File 2 only | `func_006B39A8` |
| [func_00BE4118_1_f2.c](func_00BE4118_1_f2.c) | File 2 only | `func_006B39F0` |
| [func_00BE4490_f2.c](func_00BE4490_f2.c) | File 2 only | `func_006B3D20` |
| [func_00BE8780_f2.c](func_00BE8780_f2.c) | File 2 only | `func_006B8240` |
| [func_00BEAE98_f2.c](func_00BEAE98_f2.c) | File 2 only | `func_006BA958` |
| [func_00BEBBD8_f2.c](func_00BEBBD8_f2.c) | File 2 only | `func_006BB698` |
| [func_00BECE80_f2.c](func_00BECE80_f2.c) | File 2 only | `func_006BC940` |
| [func_00BECF90_f2.c](func_00BECF90_f2.c) | File 2 only | `func_006BCA50` |
| [func_00BECFC8_f2.c](func_00BECFC8_f2.c) | File 2 only | `func_006BCA88` |
| [func_00BED2C0_f2.c](func_00BED2C0_f2.c) | File 2 only | `func_006BCD80` |
| [func_00BED318_f2.c](func_00BED318_f2.c) | File 2 only | `func_006BCDD8` |
| [func_00BED380_f2.c](func_00BED380_f2.c) | File 2 only | `func_006BCE40` |
| [func_00BF4EF0_f2.c](func_00BF4EF0_f2.c) | File 2 only | `func_006C49B0` |
| [func_00BF2048_f2.c](func_00BF2048_f2.c) | File 2 only | `func_006C1B08` |
| [func_00BF2198_f2.c](func_00BF2198_f2.c) | File 2 only | `func_006C1C58` |
| [func_00BF3020_f2.c](func_00BF3020_f2.c) | File 2 only | `func_006C2AE0` |
| [func_00BF3020_1_f2.c](func_00BF3020_1_f2.c) | File 2 only | `func_006C2D08` |
| [func_00BFBBD8_f2.c](func_00BFBBD8_f2.c) | File 2 only | `func_006D3708` |
| [func_00BFBE98_f2.c](func_00BFBE98_f2.c) | File 2 only | `func_006D39C8` |
| [func_00BFCE30_f2.c](func_00BFCE30_f2.c) | File 2 only | `func_006D4960` |
| [func_00BFCEB8_f2.c](func_00BFCEB8_f2.c) | File 2 only | `func_006D49E8` |
| [func_00BFCEB8_1_f2.c](func_00BFCEB8_1_f2.c) | File 2 only | `func_006D4DE8` |
| [func_00BFD0E8_f2.c](func_00BFD0E8_f2.c) | File 2 only | `func_006D4C18` |
| [func_006C8E58_f2.c](func_006C8E58_f2.c) | File 2 only | `func_006C8E58`, `func_006C8E80`, `func_006C8E98` |
| [hwchooser_f2.c](hwchooser_f2.c) | File 2 only | `CountAmList` |
| [keyinfo_ber.c](keyinfo_ber.c) | File 2 only | `DecodePublicKeyInfo`, `DecodePrivateKeyInfo`, `EncodePublicKeyInfoAlloc`, `EncodePrivateKeyInfoAlloc` |
| [ki.c](ki.c) | File 2 only | `KI_Item`, `KITItemAddInfo` |
| [kit_8byte.c](kit_8byte.c) | File 2 only | `KI_8Byte`, `KIT_8ByteAddInfo`, `KIT_8ByteMakeInfo` |
| [kit_24byte.c](kit_24byte.c) | File 2 only | `KI_24Byte`, `KIT_24ByteAddInfo`, `KIT_24ByteMakeInfo` |
| [kit_des8.c](kit_des8.c) | File 2 only | `KI_DES8`, `KIT_DES8AddInfo`, `KIT_DES8MakeInfo` |
| [kit_integer_items.c](kit_integer_items.c) | File 2 only | `AllocAndCopyIntegerItems` |
| [kit_misc.c](kit_misc.c) | File 2 only | `DESIsWeakKey`, `SetDESParity`, `CheckDESParity` |
| [kit_pkcs_rsaprivate.c](kit_pkcs_rsaprivate.c) | File 2 only | `KI_PKCS_RSAPrivate`, `KI_PKCS_RSAMultiPrimePrivate`, `KIT_PKCS_RSAPrivateAddInfo`, `KIT_PKCS_RSAMultiPrimeAddInfo`, `KIT_PKCS_RSAPrivateMakeInfo` and 1 more |
| [kit_rsapublic.c](kit_rsapublic.c) | File 2 only | `KI_RSAPublic`, `KIT_RSAPublicAddInfo`, `KIT_RSAPublicMakeInfo` |
| [kit_rsapublic_ber.c](kit_rsapublic_ber.c) | File 2 only | `KI_RSAPublicBER`, `KIT_RSAPublicBERAddInfo`, `KIT_RSAPublicBERMakeInfo` |
| [rcom_extra_dirstr_f2.c](rcom_extra_dirstr_f2.c) | File 2 only | `BERDecodeDirectoryString`, `DEREncodeDirectoryString`, `DEREncodeNamedBitString`, `DEREncodeBitString` |
| [rcom_extra_nsa_f2.c](rcom_extra_nsa_f2.c) | File 2 only | `AH_RSAEncryptionDecryptFinal`, `AH_RSASignatureDecryptFinal`, `CMP_ComputeWindowTable`, `CMP_EstimateMSWQuotient`, `CMP_ShiftRightByBits` and 1 more |
| [rcom_extra_plain_f2.c](rcom_extra_plain_f2.c) | File 2 only | `AH_RSAEncryptionEncryptInit`, `AH_RSAEncryptionDecryptInit`, `AH_RSAEncryptionEncryptFinal`, `AlgaChoiceChoose`, `B_DestroyAlgorithmObject` and 35 more |
| [rcom_extra_plain_b2_f2.c](rcom_extra_plain_b2_f2.c) | File 2 only |  |
| [rcom_extra_plain_r8a_f2.c](rcom_extra_plain_r8a_f2.c) | File 2 only | `ASN_FlushStreamConstructor` |
| [rcom_extra_plain_r8b_f2.c](rcom_extra_plain_r8b_f2.c) | File 2 only | `AHFeedbackCipherEncryptInit`, `func_006C4C10`, `AH_RSAEncryptionInitCommon`, `B_MemoryPoolFindAllocedObject`, `T_malloc` and 1 more |
| [rcom_extra_r8c_f2.c](rcom_extra_r8c_f2.c) | File 2 only | `AlgorithmWrapCheck`, `RandomAlgorithmCheck`, `B_MemoryPoolAlloc`, `B_MemoryPoolRealloc` |
| [rcom_extra_r8d_f2.c](rcom_extra_r8d_f2.c) | File 2 only | `CMP_Add` |
| [rcom_extra_r8e_f2.c](rcom_extra_r8e_f2.c) | File 2 only | `CMP_realloc`, `CMP_reallocNoCopy` |

Made by `tools/signs.py`.
