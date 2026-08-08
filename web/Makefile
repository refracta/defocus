ROOT := ..
BUILD_DIR := build
DIST_DIR := dist
VENDOR_DIR := $(BUILD_DIR)/vendor

EMCC ?= emcc
EMXX ?= em++
CURL ?= curl

LIBTCOD_VERSION := 1.15.1
LIBTCOD_COMMIT := f228e723f374e231d0d688c6d7f6626a98cc32ac
LIBTCOD_URL := https://codeload.github.com/libtcod/libtcod/tar.gz/refs/tags/$(LIBTCOD_VERSION)
LIBTCOD_SHA256 := 2713d8719be53db7a529cbf53064e5bc9f3adf009db339d3a81b50d471bc306f
LIBTCOD_ARCHIVE := $(VENDOR_DIR)/libtcod-$(LIBTCOD_VERSION).tar.gz
LIBTCOD_DIR := $(VENDOR_DIR)/libtcod-$(LIBTCOD_VERSION)
LIBTCOD_STAMP := $(LIBTCOD_DIR)/.emscripten-patched

COMMON_FLAGS := -O2 -pthread -DLINUX -D_GNU_SOURCE=1 -fno-strict-aliasing \
	-Wno-switch -Wno-parentheses -MMD -MP
APP_CXX_FLAGS := $(COMMON_FLAGS) -std=gnu++14 -I$(LIBTCOD_DIR)/src/libtcod
TCOD_C_FLAGS := $(COMMON_FLAGS) -std=gnu11 -I$(LIBTCOD_DIR)/src \
	-I$(LIBTCOD_DIR)/src/vendor
TCOD_CXX_FLAGS := $(COMMON_FLAGS) -std=gnu++14 -Wno-unused-result \
	-DNO_OPENGL -DLIBTCOD_STATIC -DTCOD_IGNORE_DEPRECATED \
	-I$(LIBTCOD_DIR)/src -I$(LIBTCOD_DIR)/src/vendor
PORT_FLAGS := -sUSE_SDL=2 -sUSE_ZLIB=1

APP_CPP_FILES := \
	action.cpp ai.cpp buf.cpp builder.cpp chooser.cpp config.cpp \
	dircontrol.cpp display.cpp disunion.cpp dpdf.cpp engine.cpp firefly.cpp \
	gamedef.cpp gfxengine.cpp glbdef.cpp grammar.cpp indextree.cpp item.cpp \
	language.cpp level.cpp main.cpp map.cpp mob.cpp msg.cpp panel.cpp rand.cpp scrpos.cpp \
	speed.cpp text.cpp thesaurus.cpp thread.cpp thread_std.cpp

APP_OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/app/%.o,$(APP_CPP_FILES))
TCOD_OBJECTS := \
	$(BUILD_DIR)/libtcod/libtcod.o \
	$(BUILD_DIR)/libtcod/libtcod_c.o \
	$(BUILD_DIR)/libtcod/lodepng.o \
	$(BUILD_DIR)/libtcod/utf8proc.o \
	$(BUILD_DIR)/libtcod/glad.o
OBJECTS := $(APP_OBJECTS) $(TCOD_OBJECTS)
DEPS := $(OBJECTS:.o=.d)

ASSETS := \
	$(ROOT)/defocus.cfg \
	$(ROOT)/linux/chimera.png \
	$(ROOT)/language_ko.tsv \
	$(ROOT)/names.txt \
	$(ROOT)/text.txt \
	$(ROOT)/text_ko.txt \
	fonts/NanumSquareR.ttf \
	fonts/OFL.txt \
	$(wildcard $(ROOT)/rooms/*.map)

DIST_OUTPUTS := \
	$(DIST_DIR)/index.html \
	$(DIST_DIR)/index.js \
	$(DIST_DIR)/index.wasm \
	$(DIST_DIR)/index.data \
	$(DIST_DIR)/coi-serviceworker.js \
	$(DIST_DIR)/COI-SERVICEWORKER-LICENSE.txt \
	$(DIST_DIR)/DEFOCUS-LICENSE.txt \
	$(DIST_DIR)/LIBTCOD-LICENSE.txt \
	$(DIST_DIR)/licenses.html \
	$(DIST_DIR)/fonts/NanumSquareR.ttf \
	$(DIST_DIR)/fonts/OFL.txt \
	$(DIST_DIR)/.nojekyll

.PHONY: all clean serve verify-libtoolchain

all: $(DIST_OUTPUTS)

$(DIST_OUTPUTS) &: $(OBJECTS) $(ASSETS) Makefile shell.html licenses.html pre.js \
		coi-serviceworker.js COI-SERVICEWORKER-LICENSE.txt \
		$(ROOT)/src/LICENSE.TXT
	@mkdir -p $(DIST_DIR)
	$(EMXX) $(OBJECTS) -o $(DIST_DIR)/index.html \
		-O2 -pthread $(PORT_FLAGS) \
		-sPTHREAD_POOL_SIZE=8 \
		-sPROXY_TO_PTHREAD \
		-sINITIAL_MEMORY=268435456 \
		-sALLOW_MEMORY_GROWTH=1 \
		-sMAXIMUM_MEMORY=2147483648 \
		-sSTACK_SIZE=2097152 \
		-sASSERTIONS=1 \
		-sSTACK_OVERFLOW_CHECK=1 \
		-sENVIRONMENT=web,worker \
		-sEXIT_RUNTIME=0 \
		-sFORCE_FILESYSTEM=1 \
		-lidbfs.js \
		--shell-file shell.html \
		--pre-js pre.js \
		--preload-file $(ROOT)/defocus.cfg@/defocus.cfg \
		--preload-file $(ROOT)/linux/chimera.png@/chimera.png \
		--preload-file $(ROOT)/rooms@/rooms \
		--preload-file $(ROOT)/language_ko.tsv@/language_ko.tsv \
		--preload-file $(ROOT)/names.txt@/names.txt \
		--preload-file $(ROOT)/text.txt@/text.txt \
		--preload-file $(ROOT)/text_ko.txt@/text_ko.txt
	cp coi-serviceworker.js COI-SERVICEWORKER-LICENSE.txt $(DIST_DIR)/
	cp $(ROOT)/src/LICENSE.TXT $(DIST_DIR)/DEFOCUS-LICENSE.txt
	cp $(LIBTCOD_DIR)/LICENSE.txt $(DIST_DIR)/LIBTCOD-LICENSE.txt
	cp licenses.html $(DIST_DIR)/
	mkdir -p $(DIST_DIR)/fonts
	cp fonts/NanumSquareR.ttf fonts/OFL.txt $(DIST_DIR)/fonts/
	touch $(DIST_DIR)/.nojekyll

$(LIBTCOD_ARCHIVE):
	@mkdir -p $(@D)
	$(CURL) --fail --location --retry 3 --output $@ $(LIBTCOD_URL)
	@printf '%s  %s\n' '$(LIBTCOD_SHA256)' '$@' | sha256sum --check --strict

$(LIBTCOD_STAMP): $(LIBTCOD_ARCHIVE) libtcod-1.15.1-emscripten.patch
	@mkdir -p $(VENDOR_DIR)
	@printf '%s  %s\n' '$(LIBTCOD_SHA256)' '$(LIBTCOD_ARCHIVE)' | sha256sum --check --strict
	tar -xzf $(LIBTCOD_ARCHIVE) -C $(VENDOR_DIR)
	patch --directory=$(LIBTCOD_DIR) --strip=1 < libtcod-1.15.1-emscripten.patch
	@printf '%s\n' 'tag=$(LIBTCOD_VERSION)' 'commit=$(LIBTCOD_COMMIT)' \
		'sha256=$(LIBTCOD_SHA256)' > $@

$(BUILD_DIR)/app/%.o: $(ROOT)/src/%.cpp $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMXX) $(APP_CXX_FLAGS) $(PORT_FLAGS) -c $< -o $@

$(BUILD_DIR)/libtcod/libtcod.o: $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMXX) $(TCOD_CXX_FLAGS) $(PORT_FLAGS) \
		-c $(LIBTCOD_DIR)/src/libtcod.cpp -o $@

$(BUILD_DIR)/libtcod/libtcod_c.o: $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMCC) $(TCOD_C_FLAGS) $(PORT_FLAGS) \
		-c $(LIBTCOD_DIR)/src/libtcod_c.c -o $@

$(BUILD_DIR)/libtcod/lodepng.o: $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMXX) $(TCOD_CXX_FLAGS) $(PORT_FLAGS) \
		-c $(LIBTCOD_DIR)/src/vendor/lodepng.cpp -o $@

$(BUILD_DIR)/libtcod/utf8proc.o: $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMCC) $(TCOD_C_FLAGS) $(PORT_FLAGS) \
		-c $(LIBTCOD_DIR)/src/vendor/utf8proc/utf8proc.c -o $@

$(BUILD_DIR)/libtcod/glad.o: $(LIBTCOD_STAMP)
	@mkdir -p $(@D)
	$(EMCC) $(TCOD_C_FLAGS) $(PORT_FLAGS) \
		-c $(LIBTCOD_DIR)/src/vendor/glad.c -o $@

verify-libtoolchain: $(LIBTCOD_STAMP)
	@cat $(LIBTCOD_STAMP)

serve: all
	python3 serve.py --directory $(DIST_DIR)

clean:
	rm -rf $(BUILD_DIR) $(DIST_DIR)

-include $(DEPS)
