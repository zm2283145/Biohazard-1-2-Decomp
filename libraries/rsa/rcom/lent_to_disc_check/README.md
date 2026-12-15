# Lent to disc check

**You are in:** [start](../../../README.md) > [libraries](../../..) > [rsa](../..) > [rcom](..) > **lent to disc check**

**This folder:** RCOM files listed with the secure web program that the disc check builds from (config/<ELF>/netdnas.lib.txt).

Built into NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [a_encdec.c](a_encdec.c) | Both games | `ASN_Decode`, `ASN_DecodeX`, `ASN_DecodeAny`, `_A_DecodeElement`, `_A_DecodeType` and 11 more |
| [a_misc.c](a_misc.c) | Both games | `A_IntegerBits` |
| [a_modular_ops.c](a_modular_ops.c) | Both games | `A_SetModularOperations` |
| [a_stream.c](a_stream.c) | Both games | `_A_FlushStreamFlushExtended` |
| [ah.c](ah.c) | Both games | `AHFeedbackCipherConstructor`, `AHFeedbackCipherDestructor`, `AHFeedbackCipherGetBlockLen`, `AHFeedbackCipherEncryptInit`, `AHFeedbackCipherDecryptInit` and 5 more |
| [ah_choose.c](ah_choose.c) | Both games | `AHChooseBlockCryptorConstructor`, `AHChooseBlockCryptorDestructor`, `AHChooseBlockCryptorGetBlockLen`, `AHChooseBlockCryptorEncryptInit`, `AHChooseBlockCryptorDecryptInit` and 18 more |
| [ah_chooseenc.c](ah_chooseenc.c) | Both games | `AHChooseEncryptConstructor2`, `AHChooseEncryptDestructor`, `AHChooseEncryptGetBlockLen`, `AHChooseEncryptEncryptInit`, `AHChooseEncryptDecryptInit` and 10 more |
| [ah_rsaenc.c](ah_rsaenc.c) | Both games | `AH_RSAEncryptionConstructor1`, `AH_RSAEncryptionDestructor`, `AH_RSAEncryptionGetBlockLen`, `AH_RSAEncryptionEncryptInit`, `AH_RSAEncryptionDecryptInit` and 6 more |
| [ah_rsapub.c](ah_rsapub.c) | Both games | `AH_RSAEncrypPublicConstructor`, `AHRsaPkcsPad`, `AHRsaPkcsUnpad` |
| [alg.c](alg.c) | Both games | `ALG_RSAInit`, `ALG_RSAUpdate`, `ALG_RSAFinal`, `alg_rsa_block`, `ALG_RSAContextDestroy` |
| [alga.c](alga.c) | Both games | `AlgaChoiceChoose`, `ConvertAlgaeError` |
| [asn.c](asn.c) | Both games | `ASN_AddElement`, `ASN_AddElementPointer`, `ASN_GetSubTemplate`, `ASN_IsPrintableString`, `_A_GetElementEntryCount` and 8 more |
| [asn_alloc.c](asn_alloc.c) | Both games | `ASN_EncodeAlloc`, `ASN_EncodeAllocX`, `ASN_AllocStreamConstructor`, `ASN_AllocStreamWrite` |
| [asn_stream.c](asn_stream.c) | Both games | `ASN_FlushStreamConstructor`, `ASN_FlushStreamDestructor`, `ASN_EncodeToStream`, `ASN_EncodeToStreamX`, `ASN_DecodeFromStream` and 1 more |
| [bsafe_ai.c](bsafe_ai.c) | Both games | `AI_FeedbackCipher`, `AITFeedbackCipherAddInfo`, `AIFeedbackCipherNewHandler` |
| [bsafe_ai_aes.c](bsafe_ai_aes.c) | Both games | `AI_AES_ECB`, `AI_AES128_ECB`, `AI_AES192_ECB`, `AI_AES256_ECB`, `AIT_AESAddInfo` and 1 more |
| [bsafe_ai_cbc.c](bsafe_ai_cbc.c) | Both games | `AI_CBC`, `AIT_CBCAddInfo` |
| [bsafe_ai_cbc_iv8.c](bsafe_ai_cbc_iv8.c) | Both games | `AI_CBC_IV8`, `AIT_CBC_IV8AddInfo` |
| [bsafe_ai_cfb.c](bsafe_ai_cfb.c) | Both games | `AI_CFB`, `AIT_CFBAddInfo` |
| [bsafe_ai_choose_null.c](bsafe_ai_choose_null.c) | Both games | `AITChooseEncryptNewHandler`, `AITNullAddInfo` |
| [bsafe_ai_ecaccel.c](bsafe_ai_ecaccel.c) | Both games | `AI_ECAcceleratorTable`, `AIT_ECAcceleratorTableAddInfo` |
| [bsafe_ai_ecb.c](bsafe_ai_ecb.c) | Both games | `AI_ECB`, `AIT4ByteAddInfo` |
| [bsafe_ai_gencrypt.c](bsafe_ai_gencrypt.c) | Both games | `AI_GenericCrypt`, `AIT_GenericCryptAddInfo` |
| [bsafe_ai_pkcs_rsapub.c](bsafe_ai_pkcs_rsapub.c) | Both games | `AI_PKCS_RSAPublic`, `AIT_PKCS_RSAPublicNewHandler` |
| [bsafe_ai_rc2.c](bsafe_ai_rc2.c) | Both games | `AI_RC2`, `AIT_RC2AddInfo` |
| [bsafe_ai_rc6.c](bsafe_ai_rc6.c) | Both games | `AI_RC6`, `AIT_RC6AddInfo` |
| [bsafe_ai_reset_iv.c](bsafe_ai_reset_iv.c) | Both games | `AI_RESET_IV`, `AIT_RESET_IVAddInfo` |
| [bsafe_alg.c](bsafe_alg.c) | Both games | `B_CreateAlgorithmObject`, `B_GetExtendedErrorInfo`, `B_ExtendedErrorDestructor`, `B_ExtendedErrorConstructor`, `B_DestroyAlgorithmObject` and 4 more |
| [bsafe_algobj.c](bsafe_algobj.c) | Both games | `B_AlgorithmConstructor`, `B_AlgorithmDestructor`, `B_AlgorithmCheckType`, `B_AlgorithmCheckTypeAndInitFlag`, `B_AlgorithmSetInfo` and 1 more |
| [bsafe_am_desdec.c](bsafe_am_desdec.c) | Both games | `DESDecryptQuery`, `DESDecryptSetup`, `DESDecryptBlock`, `DESDecryptRestart`, `DESDecryptBlockLen` |
| [bsafe_am_desededec.c](bsafe_am_desededec.c) | Both games | `DESEDEDecryptQuery`, `DESEDEDecryptSetup`, `DESEDEDecryptBlock`, `DESEDEDecryptRestart`, `DESEDEDecryptBlockLen` |
| [bsafe_am_desedeenc.c](bsafe_am_desedeenc.c) | Both games | `DESEDEEncryptQuery`, `DESEDEEncryptSetup`, `DESEDEEncryptBlock`, `DESEDEEncryptRestart`, `DESEDEEncryptBlockLen` |
| [bsafe_am_desenc.c](bsafe_am_desenc.c) | Both games | `DESEncryptQuery`, `DESEncryptSetup`, `DESEncryptBlock`, `DESEncryptRestart`, `DESEncryptBlockLen` |
| [bsafe_am_ecb.c](bsafe_am_ecb.c) | Both games | `ECBQuery`, `ECBInit`, `ECBEncryptUpdate`, `ECBDecryptUpdate`, `ECBFinal` and 4 more |
| [bsafe_am_rc6dec.c](bsafe_am_rc6dec.c) | Both games | `RC6DecryptQuery`, `RC6DecryptInit`, `RC6DecryptOp`, `RC6DecryptRestart`, `RC6DecryptBlockLen` |
| [bsafe_am_rc6enc.c](bsafe_am_rc6enc.c) | Both games | `RC6EncryptQuery`, `RC6EncryptInit`, `RC6EncryptOp`, `RC6EncryptRestart`, `RC6EncryptBlockLen` |
| [bsafe_am_rsa.c](bsafe_am_rsa.c) | Both games | `PKCSRSAQuery`, `PKCSRSAInit`, `PKCSRSAUpdate`, `PKCSRSAFinal`, `PKCSRSAOutputLen` and 2 more |
| [bsafe_cbc.c](bsafe_cbc.c) | Both games | `CBCQuery`, `CBCInit`, `CBCEncryptUpdate`, `CBCDecryptUpdate`, `CBCFinal` and 4 more |
| [bsafe_encdec.c](bsafe_encdec.c) | Both games | `B_EncryptInit`, `B_EncryptUpdate`, `B_EncryptFinal`, `B_DecryptInit`, `B_DecryptUpdate` and 1 more |
| [bsafe_hwchooser.c](bsafe_hwchooser.c) | Both games | `B_DestroyHardwareChooser`, `SetDeviceName`, `B_GetDevice` |
| [bsafe_infocache.c](bsafe_infocache.c) | Both games | `B_InfoCacheConstructor`, `B_InfoCacheAddInfo`, `B_InfoCacheFindInfo`, `B_InfoCacheReset` |
| [bsafe_item_equal.c](bsafe_item_equal.c) | Both games | `B_ItemEqual` |
| [bsafe_key.c](bsafe_key.c) | Both games | `B_CreateKeyObject`, `B_GetKeyExtendedErrorInfo`, `B_DestroyKeyObject`, `B_SetKeyInfo`, `B_GetKeyInfo` and 1 more |
| [bsafe_keyinfo.c](bsafe_keyinfo.c) | Both games | `B_KeySetInfo`, `B_KeyGetInfo`, `B_KeyAddItemInfo`, `B_IntegerBits` |
| [bsafe_mempool.c](bsafe_mempool.c) | Both games | `B_MemoryPoolConstructor`, `B_MemoryPoolDestructor`, `B_MemoryPoolReset`, `B_MemoryPoolAlloc`, `B_MemoryPoolAllocAndCopy` and 5 more |
| [bsafe_resize.c](bsafe_resize.c) | Both games | `ResizeContextConstructor`, `ResizeContextDestructor`, `ResizeContextMakeNewContext` |
| [bsafe_t.c](bsafe_t.c) | Both games | `T_memset`, `T_memcpy`, `T_memmove`, `T_memcmp`, `T_malloc` and 5 more |
| [cmp.c](cmp.c) | Both games | `CMP_SwapContents`, `CMP_Move`, `CMP_Compare`, `CMP_Add`, `CMP_AddCMPWord` and 6 more |
| [cmp_a2.c](cmp_a2.c) | Both games | `CMP_OctetStringToCMPInt`, `CMP_CMPIntToFixedLenOctetStr`, `CMP_CMPIntToOctetString`, `CMP_CMPWordToCMPInt`, `CMP_PowerOfTwo` |
| [cmp_addinplace.c](cmp_addinplace.c) | Both games | `CMP_AddInPlace` |
| [cmp_div.c](cmp_div.c) | Both games | `CMP_Multiply`, `CMP_Divide`, `CMP_ModularReduce`, `CMP_AppendWord`, `CMP_EstimateMSWQuotient` and 8 more |
| [cmp_modexp.c](cmp_modexp.c) | Both games | `CMP_ModExp`, `CMP_ModExpPrecomp1`, `CMP_ModExpPrecomp2`, `CMP_ModExpCRT`, `CMP_ModExpMultiPrimeCRT` and 5 more |
| [cmp_modular.c](cmp_modular.c) | Both games | `CMP_ModAdd`, `CMP_ModSubtract`, `CMP_ModMultiply`, `CMP_ModInvert` |
| [cmp_mont.c](cmp_mont.c) | Both games | `CMP_ConvertToMont`, `CMP_ConvertFromMont`, `CMP_ComputeMontCoeff`, `CMP_MontSquare`, `CMP_MontProduct` |
| [cmp_realloc.c](cmp_realloc.c) | Both games | `CMP_Constructor`, `CMP_Destructor`, `CMP_realloc`, `CMP_reallocNoCopy`, `CMP_free` |
| [cmp_shl.c](cmp_shl.c) | Both games | `CMP_SubtractInPlace`, `CMP_SubtractSigned`, `CMP_ShiftLeftByCMPWords`, `CMP_ShiftLeftByBits`, `CMP_ShiftRightByCMPWords` and 7 more |
| [keyinfo_ber.c](keyinfo_ber.c) | Both games | `DecodePublicKeyInfo`, `DecodePrivateKeyInfo`, `EncodePublicKeyInfoAlloc`, `EncodePrivateKeyInfoAlloc` |
| [ki.c](ki.c) | Both games | `KI_Item`, `KITItemAddInfo` |
| [kit_8byte.c](kit_8byte.c) | Both games | `KI_8Byte`, `KIT_8ByteAddInfo`, `KIT_8ByteMakeInfo` |
| [kit_24byte.c](kit_24byte.c) | Both games | `KI_24Byte`, `KIT_24ByteAddInfo`, `KIT_24ByteMakeInfo` |
| [kit_des8.c](kit_des8.c) | Both games | `KI_DES8`, `KIT_DES8AddInfo`, `KIT_DES8MakeInfo` |
| [kit_integer_items.c](kit_integer_items.c) | Both games | `AllocAndCopyIntegerItems` |
| [kit_misc.c](kit_misc.c) | Both games | `DESIsWeakKey`, `SetDESParity`, `CheckDESParity` |
| [kit_pkcs_rsaprivate.c](kit_pkcs_rsaprivate.c) | Both games | `KI_PKCS_RSAPrivate`, `KI_PKCS_RSAMultiPrimePrivate`, `KIT_PKCS_RSAPrivateAddInfo`, `KIT_PKCS_RSAMultiPrimeAddInfo`, `KIT_PKCS_RSAPrivateMakeInfo` and 1 more |
| [kit_rsapublic.c](kit_rsapublic.c) | Both games | `KI_RSAPublic`, `KIT_RSAPublicAddInfo`, `KIT_RSAPublicMakeInfo` |
| [kit_rsapublic_ber.c](kit_rsapublic_ber.c) | Both games | `KI_RSAPublicBER`, `KIT_RSAPublicBERAddInfo`, `KIT_RSAPublicBERMakeInfo` |

Made by `tools/signs.py`.
