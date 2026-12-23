#pragma once
#include "cast.h"
struct Shot { std::string id; float a, b; std::string lens, stop, ht, move, title, action, sound; std::function<void(Frame&, float, float)> fn; int spp = 0; float shut = .5f; };
std::vector<Shot>& shots(); struct Reg { Reg(Shot s) { shots().push_back(s); } };
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define SHOT(...) static Reg CAT(reg_, __LINE__)(Shot{__VA_ARGS__});
extern float gDt; // time since shutter open
inline float wr(float ph, float t, float rate) { return fractf(ph + (t - gDt) * rate) + gDt * rate; } // wraps without streaking across the shutter
extern float gShut0; // shot time at shutter open: use for anything that wraps
float mouth(float T); // jaw envelope from the dialogue mix, 0..1, absolute film time
void shake(Cam& c, float t, float pos, float deg, float freq = 1.4f, int seed = 1); inline V3 orbit(V3 c, float r, float deg, float y) { return {c.x + r * std::sin(deg * DEG), y, c.z + r * std::cos(deg * DEG)}; }
V3 path(const std::vector<std::pair<float, V3>>& k, float t); float keys(const std::vector<std::pair<float, float>>& k, float t); // Catmull-Rom through keyed points / eased keys
// sets and props
MP palmMesh(int v); void palm(Frame& F, V3 p, float s = 1, int v = 0, float yaw = 0); void rain(Frame& F, V3 c, int layers, float bright = 1, float speed = 9, V3 wind = {}); void dust(Frame& F, V3 c, V3 ext, int n, V3 col, float r, float t, V3 drift, int seed = 1);
void confetti(Frame& F, V3 c, V3 ext, int n, float t, int seed, bool gold = false); void candle(Frame& F, V3 p, float h, float t, int seed, float I = 1);
void hotel(Frame& F, V3 p, float yaw, int style, float on = 1); void car(Frame& F, const M34& x, float dent, float steer = 0, float spin = 0, float lights = 1); void oceanDrive(Frame& F, float t, bool lights = true); void sunsetSky(Frame& F);
void football(Frame& F, bool night); void bowl(Frame& F, bool night, float density, float t, float cheer, float phones = 0, int lodSkip = 1); void crowdArr(Frame& F, const std::vector<MP>& poses, const std::vector<M34>& x, const std::vector<V3>& tint, const Mat& m = Mat(V3(1), .85f));
const std::vector<MP>& fanPoses(); const std::vector<MP>& raverPoses(); MP ballMesh(); MP micMesh(); MP cupMesh(float r0, float r1, float h, float th = .001f); MP mugMesh(); MP bearMesh(); MP faucetMesh(); MP sinkMesh(int crack); MP shardMesh(int k); void shards(Frame& F, V3 c, V3 v, float spread, int n, float t, float g, int seed, float size = 1, V3 plane = {0, 0, 1}, float slow = 1);
void truss(Frame& F, V3 a, V3 b, float w = .35f); void screenWall(Frame& F); extern int gScreenFrame; void loadScreen(Frame& F, int frame); extern std::string gMonDir; void stageHalftime(Frame& F, float t, float on);
inline Mat steel(float r = .3f) { return metal({.55f, .57f, .60f}, r); } inline Mat chrome() { return metal({.86f, .87f, .90f}, .05f); } inline Mat black(float r = .4f) { return Mat(V3(.015f), r); }
