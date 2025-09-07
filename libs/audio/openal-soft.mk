# Simplified OpenAL Soft build for static linking
# Only essential sources needed for basic audio functionality

OPENAL_SOURCES = \
	al/auxeffectslot.cpp \
	al/buffer.cpp \
	al/effect.cpp \
	al/error.cpp \
	al/extension.cpp \
	al/filter.cpp \
	al/listener.cpp \
	al/source.cpp \
	al/state.cpp \
	alc/alc.cpp \
	alc/alu.cpp \
	alc/alconfig.cpp \
	alc/context.cpp \
	alc/device.cpp \
	alc/effects/base.cpp \
	alc/effects/null.cpp \
	alc/backends/base.cpp \
	alc/backends/null.cpp \
	alc/backends/wave.cpp \
	core/ambidefs.cpp \
	core/bformatdec.cpp \
	core/bs2b.cpp \
	core/bsinc_tables.cpp \
	core/buffer_storage.cpp \
	core/context.cpp \
	core/converter.cpp \
	core/cpu_caps.cpp \
	core/dbus_wrap.cpp \
	core/devformat.cpp \
	core/device.cpp \
	core/effects/base.cpp \
	core/effectslot.cpp \
	core/filters/base.cpp \
	core/fmt_traits.cpp \
	core/fpu_ctrl.cpp \
	core/helpers.cpp \
	core/hrtf.cpp \
	core/logging.cpp \
	core/mastering.cpp \
	core/mixer.cpp \
	core/uhjfilter.cpp \
	core/voice.cpp

# Platform-specific backends
ifeq ($(shell uname -s),Darwin)
	OPENAL_SOURCES += alc/backends/coreaudio.cpp
else
	OPENAL_SOURCES += alc/backends/alsa.cpp alc/backends/pulse.cpp
endif

OPENAL_OBJECTS = $(OPENAL_SOURCES:.cpp=.o)

# Build OpenAL Soft static library
openal-soft/libopenal.a: $(addprefix openal-soft/src/, $(OPENAL_OBJECTS))
	@echo "Building OpenAL Soft static library..."
	@ar rcs $@ $^ > /dev/null 2>&1

openal-soft/src/%.o: openal-soft/src/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -I$(OPENAL_SOFT_INC) -c $< -o $@

.PHONY: openal-soft-clean
openal-soft-clean:
	@rm -f openal-soft/src/**/*.o openal-soft/libopenal.a
