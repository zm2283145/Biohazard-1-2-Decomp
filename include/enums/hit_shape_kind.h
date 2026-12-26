/* BOTH GAMES | include > enums > hit_shape_kind.h */
/* Made by tools/enums.py from config/enums/hit_shape_kind.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_HIT_SHAPE_KIND_H
#define ENUMS_HIT_SHAPE_KIND_H

/* What a hit shape is (ShadowDef.kind): one sphere, or a capsule between two points. */
enum HitShapeKind {
    HIT_SHAPE_SPHERE = 0, /* include/hit_shapes.h: the shape code uses the first point only */
    HIT_SHAPE_CAPSULE = 1 /* include/hit_shapes.h: the shape code runs from the first point to the second */
};

#endif
