/* A binary32 product fits exactly in binary64. Keep additions in
 * order even with -fassociative-math.
 * Work backwards in pairs. Keep both alignments of the
 * window so each sample pair needs only one new extract. Keep the
 * original accumulation order for every lag, including the tail. */
#ifdef __clang__
#pragma clang fp reassociate(off)
#endif
unsigned i = data_len;
float64x2_t s0 = vdupq_n_f64(0);
float64x2_t s2 = vdupq_n_f64(0);
float64x2_t s4 = vdupq_n_f64(0);
float64x2_t s6 = vdupq_n_f64(0);
#if MAX_LAG > 8
float64x2_t s8 = vdupq_n_f64(0);
#endif
#if MAX_LAG > 10
float64x2_t s10 = vdupq_n_f64(0);
float64x2_t s12 = vdupq_n_f64(0);
#endif
float64x2_t d0 = vdupq_n_f64(0);
float64x2_t d1 = vdupq_n_f64(0);
float64x2_t d2 = vdupq_n_f64(0);
float64x2_t d3 = vdupq_n_f64(0);
float64x2_t d4 = vdupq_n_f64(0);
float64x2_t d5 = vdupq_n_f64(0);
float64x2_t d6 = vdupq_n_f64(0);
#if MAX_LAG > 8
float64x2_t d7 = vdupq_n_f64(0);
float64x2_t d8 = vdupq_n_f64(0);
#endif
#if MAX_LAG > 10
float64x2_t d9 = vdupq_n_f64(0);
float64x2_t d10 = vdupq_n_f64(0);
float64x2_t d11 = vdupq_n_f64(0);
float64x2_t d12 = vdupq_n_f64(0);
#endif
/* With seven accumulators fuse alternate steps to reduce the
 * instruction count. For fewer lags prefer shorter add latency. */
#if MAX_LAG > 10
#define ACCUM_LOW(s, v, a) s = vfmaq_laneq_f64(s, v, a, 0)
#else
#define ACCUM_LOW(s, v, a) s = s + vmulq_laneq_f64(v, a, 0)
#endif
(void)lag;
FLAC__ASSERT(lag <= MAX_LAG);
while (i >= 2) {
	float32x2_t f;
	float64x2_t a, ab;
	i -= 2;
	f = vld1_f32(data + i);
	a = vcvt_f64_f32(f);
	ab = vextq_f64(a, d0, 1);
	s0 = s0 + vmulq_laneq_f64(ab, a, 1);
	ACCUM_LOW(s0, a, a);
	s2 = s2 + vmulq_laneq_f64(d1, a, 1);
	ACCUM_LOW(s2, d0, a);
	s4 = s4 + vmulq_laneq_f64(d3, a, 1);
	ACCUM_LOW(s4, d2, a);
	s6 = s6 + vmulq_laneq_f64(d5, a, 1);
	ACCUM_LOW(s6, d4, a);
#if MAX_LAG > 8
	s8 = s8 + vmulq_laneq_f64(d7, a, 1);
	ACCUM_LOW(s8, d6, a);
#endif
#if MAX_LAG > 10
	s10 = s10 + vmulq_laneq_f64(d9, a, 1);
	ACCUM_LOW(s10, d8, a);
	s12 = s12 + vmulq_laneq_f64(d11, a, 1);
	ACCUM_LOW(s12, d10, a);
	d12 = d10;
	d11 = d9;
	d10 = d8;
	d9 = d7;
#endif
#if MAX_LAG > 8
	d8 = d6;
	d7 = d5;
#endif
	d6 = d4;
	d5 = d3;
	d4 = d2;
	d3 = d1;
	d2 = d0;
	d1 = ab;
	d0 = a;
}
#undef ACCUM_LOW
if (i) {
	float64x2_t x = vdupq_n_f64(data[--i]);
#if MAX_LAG > 10
	s12 = vfmaq_f64(s12, x, vextq_f64(d10, d12, 1));
	s10 = vfmaq_f64(s10, x, vextq_f64(d8, d10, 1));
#endif
#if MAX_LAG > 8
	s8 = vfmaq_f64(s8, x, vextq_f64(d6, d8, 1));
#endif
	s6 = vfmaq_f64(s6, x, vextq_f64(d4, d6, 1));
	s4 = vfmaq_f64(s4, x, vextq_f64(d2, d4, 1));
	s2 = vfmaq_f64(s2, x, vextq_f64(d0, d2, 1));
	s0 = vfmaq_f64(s0, x, vextq_f64(x, d0, 1));
}
vst1q_f64(autoc + 0, s0);
vst1q_f64(autoc + 2, s2);
vst1q_f64(autoc + 4, s4);
vst1q_f64(autoc + 6, s6);
#if MAX_LAG > 8
vst1q_f64(autoc + 8, s8);
#endif
#if MAX_LAG > 10
vst1q_f64(autoc + 10, s10);
vst1q_f64(autoc + 12, s12);
#endif
