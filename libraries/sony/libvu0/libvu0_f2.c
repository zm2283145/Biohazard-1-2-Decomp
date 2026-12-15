// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libvu0 > libvu0_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvu0.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned (16)));

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned (16)));

void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);

void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s);

void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);

void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);

void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);

void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);

/* Rotates a matrix about the z, then the y, then the x axis. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0RotMatrix
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot)  {
	sceVu0RotMatrixZ(m0, m1, rot[2]);
	sceVu0RotMatrixY(m0, m0, rot[1]);
	sceVu0RotMatrixX(m0, m0, rot[0]);
}

/* Builds the matrix that gives a normal's brightness for three light directions. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0NormalLightMatrix
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)  {
	float mul;
	sceVu0FVECTOR t;

	mul = -1.0;
	sceVu0ScaleVector(t, l0, mul);
	sceVu0Normalize(m[0], t);
	sceVu0ScaleVector(t, l1, mul);
	sceVu0Normalize(m[1], t);
	sceVu0ScaleVector(t, l2, mul);
	sceVu0Normalize(m[2], t);

	m[3][0] = m[3][1] = m[3][2] = 0.0f;
	m[3][3] = 1.0f;

	sceVu0TransposeMatrix(m, m);
}

/* Builds the light colour matrix from three light colours and the ambient colour. */
// src: SOCOM2 src/lib/sdk/libvu0.c sceVu0LightColorMatrix
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a)  {
	sceVu0CopyVector(m[0], c0);
	sceVu0CopyVector(m[1], c1);
	sceVu0CopyVector(m[2], c2);
	sceVu0CopyVector(m[3], a);
}
