# BRYAN. previs. Needs: libembree-dev libtbb-dev libstb-dev, and OIDN_LIB pointing at an Open Image Denoise 2.x lib directory.
OUT ?= build
OIDN_LIB ?= /usr/lib/x86_64-linux-gnu
CXXFLAGS = -std=c++20 -O3 -march=native -ffast-math -w
LD = -lembree4 -L$(OIDN_LIB) -lOpenImageDenoise -l:libtbb.so.12 -Wl,-rpath,$(OIDN_LIB) -Wl,--allow-shlib-undefined -lpthread
CORE = $(addprefix $(OUT)/,rt.o mesh.o chars.o cast.o)
all: $(OUT)/bryan $(OUT)/score $(OUT)/slate
$(OUT)/%.o: src/%.cpp src/core.h src/chars.h src/cast.h $(wildcard src/shots.h)
	@mkdir -p $(OUT); $(CXX) $(CXXFLAGS) -c $< -o $@
$(OUT)/bryan: $(CORE) $(OUT)/sets.o $(OUT)/act1.o $(OUT)/act2.o $(OUT)/act3.o $(OUT)/act4.o $(OUT)/act5.o $(OUT)/act6.o $(OUT)/main.o
	$(CXX) $^ -o $@ $(LD)
$(OUT)/casttest: $(CORE) $(OUT)/casttest.o
	$(CXX) $^ -o $@ $(LD)
$(OUT)/score: src/score.cpp
	@mkdir -p $(OUT); $(CXX) -std=c++20 -O2 -march=native -w $< -o $@
$(OUT)/slate: src/slate.cpp
	@mkdir -p $(OUT); $(CXX) -std=c++20 -O2 -w $< -o $@
