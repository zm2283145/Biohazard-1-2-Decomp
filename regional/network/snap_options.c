// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: tagged values sent with a login, and the estimate of how long answers take. */
#include "regional/network/snap.h"

/* The values are not aligned: a count, then a two-byte tag and a four-byte value for each. */
s32 SnapOptions_Get(void *options, s16 tag, s32 *value) {
    s16 count;
    s16 found;
    s32 data;
    u8 *next;

    next = options;
    memcpy(&count, next, 2);
    next += 2;
    while (count > 0) {
        memcpy(&found, next, 2);
        next += 2;
        if (found == tag) {
            memcpy(&data, next, 4);
            break;
        }
        next += 4;
        count--;
    }
    if (found == tag) {
        *value = data;
        return 0;
    }
    return -1;
}

s32 SnapOptions_Clear(void *options) {
    s16 count = 0;

    memcpy(options, &count, 2);
    return 0;
}

s32 SnapOptions_Set(void *options, s16 tag, s32 value) {
    s16 count;
    s16 found;
    s32 data;
    u8 *next;
    s32 i;

    next = options;
    memcpy(&count, next, 2);
    next += 2;
    for (i = 0; i < count; i++) {
        memcpy(&found, next, 2);
        next += 2;
        if (found == tag) {
            break;
        }
        next += 4;
    }
    if (i == count) {
        count++;
        memcpy(options, &count, 2);
        found = tag;
        memcpy(next, &found, 2);
        next += 2;
    }
    data = value;
    memcpy(next, &data, 4);
    return 0;
}

/* Not matched yet: it multiplies with the registers swapped. */
s32 SnapOptions_Size(void *options) {
    s16 count;
    u8 *next;
    s32 size;

    memcpy(&count, options, 2);
    size = count;
    size = size * (s32)sizeof(s16) + size * (s32)sizeof(s32) + (s32)sizeof(s16);
    return size;
}

s32 SnapOptions_ToNetwork(void *options) {
    u8 *next = options;
    s16 count;
    s16 tag;
    s32 value;
    s32 left;

    memcpy(&count, next, 2);
    left = count;
    count = Net_HostToNetwork16(count);
    memcpy(next, &count, 2);
    next += 2;
    while (left > 0) {
        memcpy(&tag, next, 2);
        tag = Net_HostToNetwork16(tag);
        memcpy(next, &tag, 2);
        next += 2;
        memcpy(&value, next, 4);
        value = Net_HostToNetwork32(value);
        memcpy(next, &value, 4);
        next += 4;
        left--;
    }
    return 0;
}

s32 SnapOptions_ToHost(void *options) {
    u8 *next = options;
    s16 count;
    s16 tag;
    s32 value;
    s32 left;

    memcpy(&count, next, 2);
    count = Net_NetworkToHost16(count);
    left = count;
    memcpy(next, &count, 2);
    next += 2;
    while (left > 0) {
        memcpy(&tag, next, 2);
        tag = Net_NetworkToHost16(tag);
        memcpy(next, &tag, 2);
        next += 2;
        memcpy(&value, next, 4);
        value = Net_NetworkToHost32(value);
        memcpy(next, &value, 4);
        next += 4;
        left--;
    }
    return 0;
}

/* Between 17 and 32000 milliseconds, and never more than ten times the last estimate. */
void Snap_UpdateLatency(s32 *latency, s32 now, s32 firstSent, s32 answeredSent, s32 sendCount, s32 unused) {
    s32 last = *latency;
    s32 next;

    if (sendCount > 0) {
        if (answeredSent != 0) {
            next = now - answeredSent;
        } else {
            next = now - firstSent + 34;
        }
    } else {
        next = now - firstSent;
    }
    if (next < 17) {
        next = 17;
    }
    if (next > 32000) {
        next = 32000;
    }
    if (last > 0 && next / last > 10) {
        next = last * 10;
    }
    *latency = next;
}
