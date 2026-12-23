"""Scratch dialogue. Kokoro-82M (Apache-2.0) through onnxruntime.  voices.py MODEL.onnx VOICE_DIR OUT_DIR
Phonemes are written by hand so "Bryan" and the comedy stresses land the same way every time."""
import sys, os, wave, numpy as np, onnxruntime as ort
V = {";":1,":":2,",":3,".":4,"!":5,"?":6,"—":9,"…":10,"\"":11,"(":12,")":13,"“":14,"”":15," ":16,"A":24,"I":25,"O":31,"Q":33,"W":39,"Y":41,"ᵊ":42,"a":43,"b":44,"d":46,"e":47,"f":48,"h":50,"i":51,"j":52,"k":53,"l":54,"m":55,"n":56,"o":57,"p":58,"s":61,"t":62,"u":63,"v":64,"w":65,"z":68,"ɑ":69,"ɐ":70,"ɒ":71,"æ":72,"ɔ":76,"ð":81,"ʤ":82,"ə":83,"ɛ":86,"ɜ":87,"ɡ":92,"ɪ":102,"ŋ":112,"θ":119,"ɹ":123,"ɾ":125,"ʃ":131,"ʧ":133,"ʊ":135,"ʌ":138,"ʒ":147,"ˈ":156,"ˌ":157,"ː":158,"ᵻ":177}
LINES = {
 'vo1':  ("mˈQst mˈɛn… ɑː ˈɔːdᵊnɹi.", ['bm_george','bm_fable','bm_daniel','bm_lewis'], (.80,.88)),
 'vo2':  ("bˌʌt bɹˈIən… ɪz nˌɒt ʤˈʌst… wˈʌn mˈan.", ['bm_george','bm_fable','bm_daniel','bm_lewis'], (.85,.95)),
 'vo3':  ("ʧˈuːz jɔː bɹˈIən.", ['bm_george','bm_fable','bm_daniel','bm_lewis'], (.75,.85)),
 'bro':  ("bɹˈO. mI kˈɑɹ.", ['am_fenrir','am_michael','am_puck','am_onyx'], (.85,.95)),
 'rap1': ("vˈæmpˌIəɹ ɔn mI hˈʊd, mˈæn, lˈʊk æt mI pˈAnt!", ['am_fenrir','am_michael','am_puck'], (1.15,1.25)),
 'rap2': ("ju ɡˌʌnə pˈA fɔɹ ðˈæt? kəz ɪnʃˈʊɹəns ˈAnt!", ['am_fenrir','am_michael','am_puck'], (1.15,1.25)),
 'rap3': ("ˈOʃən dɹˈIv ɡlˈOɪn, ænd Im stˈɪl ɪn mI lˈAn!", ['am_fenrir','am_michael','am_puck'], (1.15,1.25)),
 'rap4': ("ˈælɪks mˈAnə, bˈAbi! pˌʊt ɹəspˈɛkt ɔn ðə nˈAm!", ['am_fenrir','am_michael','am_puck'], (1.2,1.3)),
 'vic1': ("kˈæməɹə tˈu! ɡˈɛt ˌɔn ðə dˈInəsˌɔɹ!", ['am_eric','am_adam','am_michael','am_onyx'], (1.15,1.25)),
 'vic2': ("ɪz ðˈæt ɐ ɹˈæptəɹ?! ˌɔn ðə fˈɔɹɾi?!", ['am_eric','am_adam','am_michael','am_onyx'], (1.0,1.1)),
}
if __name__ == '__main__':
    s = ort.InferenceSession(sys.argv[1], providers=['CPUExecutionProvider']); n = [i.name for i in s.get_inputs()]; os.makedirs(sys.argv[3], exist_ok=True)
    for k, (ph, vs, sp) in LINES.items():
        miss = [c for c in ph if c not in V]; assert not miss, (k, miss); ids = [V[c] for c in ph]
        for v in vs:
            st = np.fromfile(f'{sys.argv[2]}/{v}.bin', np.float32).reshape(-1, 1, 256)[len(ids)]
            for q in sp:
                a = s.run(None, {n[0]: np.array([[0, *ids, 0]], np.int64), n[1]: st, n[2]: np.array([q], np.float32)})[0].reshape(-1)
                e = np.abs(a) > .012; i, j = np.argmax(e), len(a) - np.argmax(e[::-1]); a = a[max(0, i - 480):j + 1400]; a = a / np.abs(a).max() * .9
                w = wave.open(f'{sys.argv[3]}/{k}_{v}_{q}.wav', 'wb'); w.setparams((1, 2, 24000, 0, 'NONE', '')); w.writeframes((a * 32767).astype('<i2').tobytes()); w.close()
                # pitch movement (semitone std) is the measurable proxy for "not robotic"
                f0 = []
                for o in range(0, len(a) - 1200, 480):
                    x = a[o:o + 1200] - a[o:o + 1200].mean()
                    if (x ** 2).mean() < 4e-4: continue
                    r = np.correlate(x, x, 'full')[1199:]; l = 60 + np.argmax(r[60:340]); 
                    if r[l] > .45 * r[0]: f0.append(24000 / l)
                f0 = np.array(f0) if f0 else np.array([1.]); print(f'{k:5s}{v:12s}{q:5.2f} {len(a)/24000:5.2f}s  f0 {np.median(f0):5.0f} Hz  range {12*np.log2(np.percentile(f0,92)/np.percentile(f0,8)):4.1f} st')
