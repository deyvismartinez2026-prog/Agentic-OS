#pragma once
#include "shots.h"
// Put a hand around something: c = point on the object's axis, up = thumb direction, n = palm normal (towards the object), r = object radius. Character space.
inline void grip(Pose& p, bool left, V3 c, V3 up, V3 n, float r) { up = norm(up); n = norm(n - up * dot(n, up)); V3 X = left ? cross(up, n) : cross(n, up); V3 w = c - n * (r - .012f) - (X * .062f + n * .034f) * 1.06f; if (left) p.hL = w, p.fL = X, p.pL = n; else p.hR = w, p.fR = X, p.pR = n; }
inline M34 held(const Posed& o, bool left, float r, float below) { M34 h = o.hand(left), m; m.y = norm(h.z); m.x = norm(h.x); m.z = cross(m.x, m.y); m.p = h.p + norm(h.y) * (r - .012f) - m.y * below; return m; } // object whose y axis runs along the thumb
inline void sit(Pose& p, float drop = .44f) { p.hip = {0, -drop, 0}; p.ftL = {.16f, 0, .46f}; p.ftR = {-.16f, 0, .46f}; }
inline void breathe(Pose& p, float t, float a = 1) { p.chest.x += std::sin(t * 1.7f) * .8f * a; p.shL += std::sin(t * 1.7f) * .8f * a; p.shR += std::sin(t * 1.7f) * .8f * a; }
inline float blink(float t, std::initializer_list<float> at) { float l = 0; for (float a : at) l = std::max(l, 1 - std::fabs(t - a) / .10f); return clampf(l); }
