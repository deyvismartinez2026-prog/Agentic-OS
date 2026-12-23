#pragma once
#include "core.h"
enum Bn { HIPS, SPINE, CHEST, NECK, HEAD, JAW, EYEL, EYER, LUL, LUR, LLL, LLR, BRIL, BROL, BRIR, BROR, CNL, CNR, LIPU, CLAL, UAL, FAL, FTL, HAL, FNL, CLAR = FNL + 15, UAR, FAR_, FTR, HAR, FNR, THL = FNR + 15, SHL, FOL, TOL, THR, SHR, FOR_, TOR, NB };
struct HandP { float c[5] = {.25f, .32f, .36f, .40f, .44f}; float spread = 0; HandP() {} HandP(float a) { for (float& x : c) x = a; } HandP(float t, float i, float m, float r, float p, float s = 0) : c{t, i, m, r, p}, spread(s) {} };
struct Pose { V3 pos; float yaw = 0, pitch = 0, roll = 0, sc = 1; V3 hip, hipR, spine, chest, neck, head; V3 hL{.27f, .90f, .10f}, hR{-.27f, .90f, .10f}, eL{.45f, 0, -1}, eR{-.45f, 0, -1}, fL{0, -1, .15f}, fR{0, -1, .15f}, pL{-1, 0, 0}, pR{1, 0, 0}; float shL = 0, shR = 0; V3 ftL{.13f, 0, 0}, ftR{-.13f, 0, 0}; float fpL = 0, fpR = 0, tyL = 10, tyR = -10; V3 kL{.12f, 0, 1}, kR{-.12f, 0, 1}; HandP gL, gR;
  float jaw = 0, smile = 0, frown = 0, brow = 0, browL = 0, browR = 0, anger = 0, lid = 0, squint = 0, gx = 0, gy = 0, pucker = 0; };
enum Top { T_NONE, T_POLO, T_COAT, T_TORN, T_SILK, T_TANK, T_SUIT, T_COVER, T_SHIRT, T_JERSEY };
enum Hair { H_BALD, H_FADE, H_SLICK, H_CURLY, H_SHORT };
struct Look { V3 skin{.56f, .305f, .185f}; float bulk = 1, belly = .15f; int hair = H_FADE; V3 hairC{.020f, .013f, .010f}; int beard = 2; /*0 none 1 goatee 2 full*/ float grey = .06f; int top = T_POLO; V3 topC{.012f, .022f, .085f}, trim{.02f}; Mat topM; bool shorts = false; V3 pantC{.035f, .037f, .042f}; V3 shoeC{.02f}, sockC{0.02f}; bool gloves = false, harness = false, paint = false, tattoo = false, fangs = false, wolf = false, headset = false, helmet = false, glasses = false, chain = false, lanyard = false, lapel = false, pads = false; V3 helmC{.7f, .45f, .08f}, stripe{.7f, .45f, .08f}; V3 iris{.13f, .06f, .025f}; int number = 0; float lod = 1; int seed = 1; bool wet = false; float fibers = 1; bool earcup = true; };
struct Part { MP rest; std::vector<std::array<uint8_t, 4>> bi; std::vector<std::array<float, 4>> bw; Mat mat; int tag = 0; };
struct Model { std::vector<Part> parts; Look L; V3 J[NB]; std::vector<MP> pool; };
struct Posed { M34 K[NB]; M34 root; const Model* m; V3 at(int b, V3 restPt) const { return xfp(K[b], restPt); } V3 joint(int b) const { return xfp(K[b], m->J[b]); } M34 hand(bool left) const; /* X fingers, Y palm normal, Z thumb; origin palm */ M34 headF() const { M34 k = K[HEAD]; k.p = joint(HEAD); return k; } };
enum PartTag { PT_NONE, PT_GLASSES, PT_CUPL, PT_FLED };
Model* makeModel(const Look& L); Posed solve(const Model& m, const Pose& p); Posed chr(Frame& f, Model* m, const Pose& p, int hideTag = -1, float ledMul = 1); MP bake(Model* m, const Pose& p); extern int gPass;
void runPose(Pose& p, float ph, float stride = .75f, float lift = .32f, float lean = 14); MP makeDino(); MP makeDinoHead();
extern float gGlassSlide; extern M34 gCupL; // props driven per shot
