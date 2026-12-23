// BRYAN. previs - core: math, noise, geometry, scene description (immediate mode), path tracer interface.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <map>
#include <functional>
#include <algorithm>
#include <memory>
#include <atomic>
#include <embree4/rtcore.h>
#include <tbb/parallel_for.h>
#include <tbb/blocked_range.h>

constexpr float PI = 3.14159265f, DEG = PI / 180;
struct V3 { float x = 0, y = 0, z = 0; V3() {} V3(float a) : x(a), y(a), z(a) {} V3(float a, float b, float c) : x(a), y(b), z(c) {}
  float operator[](int i) const { return (&x)[i]; } float& operator[](int i) { return (&x)[i]; } };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3 operator/(V3 a, V3 b) { return {a.x / b.x, a.y / b.y, a.z / b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(float s, V3 a) { return a * s; }
inline V3 operator/(V3 a, float s) { return a * (1 / s); }
inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3& operator+=(V3& a, V3 b) { a = a + b; return a; }
inline V3& operator*=(V3& a, V3 b) { a = a * b; return a; }
inline V3& operator*=(V3& a, float b) { a = a * b; return a; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-12f ? a / l : V3(0, 1, 0); }
inline float maxc(V3 a) { return std::max(a.x, std::max(a.y, a.z)); }
inline float lum(V3 a) { return .2126f * a.x + .7152f * a.y + .0722f * a.z; }
inline V3 vmax(V3 a, V3 b) { return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}; }
inline V3 vmin(V3 a, V3 b) { return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)}; }
inline V3 vabs(V3 a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
inline float clampf(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline float ss(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return t * t * (3 - 2 * t); }       // smoothstep, works reversed too
inline float ss5(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return t * t * t * (t * (6 * t - 15) + 10); }
inline float lin(float a, float b, float x) { return clampf((x - a) / (b - a)); }
inline float easeOut(float a, float b, float x, float p = 3) { return 1 - std::pow(1 - lin(a, b, x), p); }
inline float easeIn(float a, float b, float x, float p = 3) { return std::pow(lin(a, b, x), p); }
inline float fractf(float x) { return x - std::floor(x); }

struct M34 { V3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, p; };
inline V3 xfv(const M34& m, V3 v) { return m.x * v.x + m.y * v.y + m.z * v.z; }
inline V3 xfp(const M34& m, V3 v) { return xfv(m, v) + m.p; }
inline M34 operator*(const M34& a, const M34& b) { return {xfv(a, b.x), xfv(a, b.y), xfv(a, b.z), xfp(a, b.p)}; }
inline M34 T(V3 p) { M34 m; m.p = p; return m; }
inline M34 T(float x, float y, float z) { return T(V3(x, y, z)); }
inline M34 S(V3 s) { M34 m; m.x = {s.x, 0, 0}; m.y = {0, s.y, 0}; m.z = {0, 0, s.z}; return m; }
inline M34 R(V3 ax, float deg) { ax = norm(ax); float c = std::cos(deg * DEG), s = std::sin(deg * DEG), k = 1 - c; M34 m;
  m.x = {ax.x * ax.x * k + c, ax.x * ax.y * k + ax.z * s, ax.x * ax.z * k - ax.y * s}; m.y = {ax.x * ax.y * k - ax.z * s, ax.y * ax.y * k + c, ax.y * ax.z * k + ax.x * s};
  m.z = {ax.x * ax.z * k + ax.y * s, ax.y * ax.z * k - ax.x * s, ax.z * ax.z * k + c}; return m; }
inline M34 RX(float d) { return R({1, 0, 0}, d); } inline M34 RY(float d) { return R({0, 1, 0}, d); } inline M34 RZ(float d) { return R({0, 0, 1}, d); }
inline M34 about(V3 c, const M34& r) { return T(c) * r * T(-c); }
inline M34 inv(const M34& m) { V3 a = cross(m.y, m.z), b = cross(m.z, m.x), c = cross(m.x, m.y); float d = 1 / dot(m.x, a); M34 r; r.x = V3(a.x, b.x, c.x) * d; r.y = V3(a.y, b.y, c.y) * d; r.z = V3(a.z, b.z, c.z) * d; r.p = {}; r.p = -xfv(r, m.p); return r; }
inline M34 frame(V3 X, V3 Yh) { M34 m; m.x = norm(X); m.y = norm(Yh - m.x * dot(Yh, m.x)); m.z = cross(m.x, m.y); return m; }
inline M34 mixm(const M34& a, const M34& b, float t) { M34 m; m.x = norm(mix(a.x, b.x, t)); m.y = mix(a.y, b.y, t); m.y = norm(m.y - m.x * dot(m.y, m.x)); m.z = cross(m.x, m.y); m.p = mix(a.p, b.p, t); return m; }
inline M34 align(V3 a, V3 b, float r0 = 1) { V3 d = b - a; V3 h = std::fabs(norm(d).y) > .95f ? V3(1, 0, 0) : V3(0, 1, 0); M34 m; m.y = d; m.x = norm(cross(h, d)) * r0; m.z = norm(cross(m.x, d)) * r0; m.p = a; return m; } // unit cylinder (y 0..1) onto a-b

struct Rng { uint32_t s; Rng(uint32_t a = 1, uint32_t b = 0) { s = a * 0x9E3779B9u ^ (b * 0x85EBCA6Bu + 0x1234567u); u32(); u32(); }
  uint32_t u32() { s = s * 747796405u + 2891336453u; uint32_t w = ((s >> ((s >> 28) + 4)) ^ s) * 277803737u; return (w >> 22) ^ w; }
  float f() { return (u32() >> 8) * (1.f / 16777216.f); } float r(float a, float b) { return a + (b - a) * f(); }
  V3 sph() { float z = r(-1, 1), a = f() * 2 * PI, q = std::sqrt(1 - z * z); return {q * std::cos(a), q * std::sin(a), z}; } };
inline uint32_t hashi(int x, int y, int z) { uint32_t h = x * 374761393u + y * 668265263u + z * 2147483647u + 1274126177u; h = (h ^ (h >> 13)) * 1274126177u; return h ^ (h >> 16); }
inline float hash1(int x, int y = 0, int z = 0) { return (hashi(x, y, z) & 0xffffff) * (1.f / 16777216.f); }
inline float noise(V3 p) { int X = (int)std::floor(p.x), Y = (int)std::floor(p.y), Z = (int)std::floor(p.z); float fx = p.x - X, fy = p.y - Y, fz = p.z - Z; fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
  auto h = [&](int a, int b, int c) { return hash1(X + a, Y + b, Z + c); };
  return mix(mix(mix(h(0, 0, 0), h(1, 0, 0), fx), mix(h(0, 1, 0), h(1, 1, 0), fx), fy), mix(mix(h(0, 0, 1), h(1, 0, 1), fx), mix(h(0, 1, 1), h(1, 1, 1), fx), fy), fz); }
inline float fbm(V3 p, int o = 4) { float a = .5f, s = 0; for (int i = 0; i < o; i++) { s += a * noise(p); p = p * 2.03f + V3(1.7f, 9.2f, 3.1f); a *= .5f; } return s; }
inline V3 noise3(float t, int seed) { return {fbm({t, seed * 7.1f, .5f}, 3) - .44f, fbm({t, seed * 3.3f, 5.5f}, 3) - .44f, fbm({t, seed * 5.7f, 9.5f}, 3) - .44f}; } // handheld wobble

// ---------------------------------------------------------------- materials
enum Tex { TX_NONE, TX_TILE, TX_WET, TX_CONCRETE, TX_TURF, TX_EYE, TX_BRUSHED, TX_RUST, TX_SCREEN, TX_WINDOWS, TX_WATER, TX_SAND, TX_VELVET, TX_CLOTH, TX_SEATS, TX_PAPER, TX_GAUGE, TX_CARPAINT, TX_STAGE, TX_DUCO, TX_SLIME, TX_RIB, TX_CONE, TX_LEDWALL, TX_CROWDLIGHTS, TX_SKIN, TX_BROCADE, TX_ROOFGRID, TX_GROOVE, TX_SATIN, TX_HAZARD, TX_FLAME, TX_FLOORLINE, TX_CITYGROUND, TX_BARREL };
struct Mat { V3 col{.8f}; float rough = .5f, metal = 0, spec = .04f, coat = 0, trans = 0, ior = 1.45f, opac = 1, sss = 0; V3 emit{0}; int tex = 0; float ts = 1; V3 col2{0}; bool thin = false, noshadow = false; float p0 = 0;
  Mat() {} Mat(V3 c, float r = .5f, float m = 0) : col(c), rough(r), metal(m) {}
  Mat& T(int t, float s = 1, V3 c2 = {}) { tex = t; ts = s; col2 = c2; return *this; } Mat& E(V3 e) { emit = e; noshadow = true; return *this; } Mat& C(float c) { coat = c; return *this; } Mat& Sp(float c) { spec = c; return *this; } Mat& O(float o) { opac = o; noshadow = true; return *this; } Mat& Ss(float s) { sss = s; return *this; } Mat& P(float p) { p0 = p; return *this; } };
inline Mat glow(V3 e) { Mat m(V3(0), 1); m.E(e); return m; }
inline Mat glass(V3 tint = {1, 1, 1}, bool thin = true, float rough = 0) { Mat m(tint, rough); m.trans = 1; m.thin = thin; m.noshadow = true; return m; }
inline Mat metal(V3 c, float r) { return Mat(c, r, 1); }

struct Mesh { bool cav = false; /* near-black vertex colour means a deep crack: no gloss */ std::vector<V3> V, N, C, V1; std::vector<V3> Rst; std::vector<uint32_t> F; std::vector<float> Rad; int kind = 0; // 0 tris, 1 flat linear curves (F = start index), 2 spheres
  bool dyn = false; RTCScene sc = nullptr; RTCGeometry g = nullptr; bool dirty = true; bool two = false; ~Mesh() { if (sc) rtcReleaseScene(sc); if (g) rtcReleaseGeometry(g); }
  void normals(); void add(const Mesh& o, const M34& x = {}, V3 tint = V3(-1)); int nf() const { return kind == 0 ? F.size() / 3 : F.size(); } };
using MP = std::shared_ptr<Mesh>;

struct Light { int type = 0; V3 p, d, u, v, col; float r = .1f, ci = 1, co = -2; bool vol = false; float fall = 0; }; // 0 point/spot 1 quad 2 sun
struct Beam { V3 a, b, col; float r; float soft; };
struct Sky { V3 zen{0}, hor{0}, gnd{0}; float hexp = .5f; V3 sunD{0, 1, 0}, sunC{0}, glowC{0}; float sunR = .5f, glowP = 8, stars = 0, clouds = 0; V3 cloudC{1}; V3 moonD{0, 1, 0}; float moonR = 0; V3 moonC{1}; float light = 1; };
struct Fog { float dens = 0, h0 = 0, hf = 0, noise = 0, ns = .5f, tmax = 60; V3 alb{1}, amb{0}; float g = .3f; V3 wind{0}; float low = 0, lowTop = 1; };  // low: extra ground smoke below lowTop
struct Cam { V3 eye{0, 1.6f, 5}, at{0, 1, 0}; float lens = 35, T = 2.8f, focus = -1, roll = 0; V3 up{0, 1, 0}; V3 shift{0}; };
struct Grade { float exp = 1, con = 1.08f, sat = 1.06f, bloom = .10f, streak = .05f, vig = .35f, grain = .035f, ca = .6f; V3 lift{0}, gain{1}, shadowT{0}; float fade = 0; V3 fadeC{0}; int kaleido = 0; float kmix = 0; float krot = 0; float white = 0; float blurR = 0; };
struct Inst { MP m; M34 x; Mat mat; };
struct InstArr { MP m; std::vector<M34> x; std::vector<V3> tint; Mat mat; };

struct Frame { // immediate-mode scene description; shots fill this once per shutter time
  std::vector<Inst> I; std::vector<InstArr> A; std::vector<Light> L; std::vector<Beam> B; Sky sky; Fog fog; Cam cam; Grade g; float t = 0; int pool = 0; V3 amb{0}; int bounces = 3; float clampI = 6; int sppMul = 1; const std::vector<uint8_t>* screen = nullptr; int sw = 0, sh = 0;
  void put(MP m, const M34& x, const Mat& mat) { I.push_back({m, x, mat}); }
  void put(MP m, const Mat& mat) { put(m, M34(), mat); }
  void point(V3 p, V3 col, float r = .1f, bool vol = false) { Light l; l.p = p; l.col = col; l.r = r; l.vol = vol; L.push_back(l); }
  void spot(V3 p, V3 at, V3 col, float inDeg, float outDeg, float r = .1f, bool vol = true) { Light l; l.p = p; l.d = norm(at - p); l.col = col; l.r = r; l.ci = std::cos(inDeg * DEG); l.co = std::cos(outDeg * DEG); l.vol = vol; L.push_back(l); }
  void area(V3 c, V3 at, float w, float h, V3 col, bool vol = false) { Light l; l.type = 1; l.p = c; l.d = norm(at - c); V3 up = std::fabs(l.d.y) > .95f ? V3(0, 0, 1) : V3(0, 1, 0); l.u = norm(cross(up, l.d)) * (w * .5f); l.v = norm(cross(l.d, l.u)) * (h * .5f); l.col = col; l.vol = vol; L.push_back(l); }
  void sun(V3 dir, V3 col, float angDeg = 1) { Light l; l.type = 2; l.d = norm(dir); l.col = col; l.r = std::tan(angDeg * DEG); l.vol = false; L.push_back(l); }
  void beam(V3 a, V3 b, V3 col, float r, float soft = 6) { B.push_back({a, b, col, r, soft}); } };

// ---------------------------------------------------------------- mesh makers (cached by caller via static)
using Sdf = std::function<float(V3)>; using ColF = std::function<V3(V3)>;
MP sculpt(const Sdf& f, V3 lo, V3 hi, float cell, const ColF& col = nullptr);
MP box(V3 half, float bevel = 0); MP cyl(int n = 32, bool cap = true, float r1 = 1); /* r=1,y 0..1 */ MP sphere(int n = 24); MP quad(float w, float h); /* xz plane, +y */ MP torus(float R, float r, int n = 48, int m = 12, float arc = 360);
MP lathe(const std::vector<V3>& prof, int n = 48); /* (r,y,_) */ MP tube(const std::vector<V3>& pts, float r, int n = 10, float r1 = -1); MP gridf(int nx, int nz, const std::function<V3(float, float)>& f); MP merge(std::initializer_list<std::pair<MP, M34>> l);
MP curves(const std::vector<V3>& pts, const std::vector<float>& rad, int per, const std::vector<V3>& col); MP points(const std::vector<V3>& p, const std::vector<float>& r, const std::vector<V3>& c = {}); MP textMesh(const std::string& s, float h, float depth, const char* font = nullptr);

inline float smin(float a, float b, float k) { float h = std::max(k - std::fabs(a - b), 0.f) / k; return std::min(a, b) - h * h * k * .25f; }
inline float smax(float a, float b, float k) { return -smin(-a, -b, k); }
inline float sdCap(V3 p, V3 a, V3 b, float r0, float r1) { V3 pa = p - a, ba = b - a; float h = clampf(dot(pa, ba) / dot(ba, ba)); return len(pa - ba * h) - mix(r0, r1, h); }
inline float sdEll(V3 p, V3 c, V3 r) { p = p - c; float k0 = len(p / r), k1 = len(p / (r * r)); return k1 < 1e-9f ? -std::min(r.x, std::min(r.y, r.z)) : k0 * (k0 - 1) / k1; }
inline float sdBox(V3 p, V3 c, V3 h, float r) { V3 q = vabs(p - c) - h + V3(r); return len(vmax(q, V3(0))) + std::min(maxc(q), 0.f) - r; }

struct RenderOpt { int w = 1280, h = 536, spp = 8, outw = 1920, outh = 804; int fi = 0; bool denoise = true; };
void rtInit(); void renderFrame(Frame& a, Frame& b, const RenderOpt& o, std::vector<uint8_t>& rgb);
std::vector<uint8_t> gradeOnly(std::vector<float>& hdr, int w, int h, const Grade& g, int fi);
