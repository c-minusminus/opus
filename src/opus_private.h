#pragma once

#define OPUS_INT32_MAX (opus_int32)0x7FFFFFFF

#define MODE_SILK_ONLY 1000
#define MODE_HYBRID 1001
#define MODE_CELT_ONLY 1002

void opus_pcm_soft_clip_impl(float *_x, int N, int C, float *declip_mem, int arch);
int opus_decode_native(OpusDecoder *st, const unsigned char *data, opus_int32 len, opus_res *pcm, int frame_size, int decode_fec, int self_delimited, opus_int32 *packet_offset, int soft_clip);
int opus_packet_parse_impl(const unsigned char *data, opus_int32 len, int self_delimited, unsigned char *out_toc, const unsigned char *frames[48], opus_int16 size[48], int *payload_offset, opus_int32 *packet_offset, const unsigned char **padding, opus_int32 *padding_len);

static OPUS_INLINE int align(int i) {
    struct foo {char c; union { void* p; opus_int32 i; opus_val32 v; } u;};
    unsigned int alignment = offsetof(struct foo, u);
    return ((i + alignment - 1) / alignment) * alignment;
}
