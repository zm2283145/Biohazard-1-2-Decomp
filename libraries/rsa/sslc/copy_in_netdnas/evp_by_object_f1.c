// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > rsa > sslc > copy in netdnas > evp_by_object_f1.c */
/* netdnas (File 1): the two lookups that take an ASN.1 object identifier instead of its number: turn the object into
   its number with func_006E8388 (OBJ_obj2nid), then look the digest or the cipher up by number. File 2's overlay builds
   these from the library list. */

typedef struct ASN1_OBJECT ASN1_OBJECT;

extern int func_006E8388(ASN1_OBJECT *obj);
extern void *func_006E5088(int nid); /* digest by number */
extern void *func_006E50B0(int nid); /* cipher by number */

/* likely: EVP_OBJ_get_digestbyobj (high; File 2's overlay names its identical twin at 0x6D4810 so) */
void *func_006E50D8(ASN1_OBJECT *obj) {
    return func_006E5088(func_006E8388(obj));
}

/* likely: EVP_OBJ_get_cipherbyobj (high; the twin at 0x6D4838) */
void *func_006E5100(ASN1_OBJECT *obj) {
    return func_006E50B0(func_006E8388(obj));
}
