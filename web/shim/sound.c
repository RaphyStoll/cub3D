#include <AL/al.h>
#include <AL/alc.h>
#include <emscripten.h>
#include <stdbool.h>
#include "mlx_web.h"

#undef alcDestroyContext
#undef alListenerf

void	alcDestroyContext(ALCcontext *context);
void	alListenerf(ALenum param, ALfloat value);

/* Silent until the page calls web_sound: the visitor decides. */
static bool	g_muted = true;

EM_JS_DEPS(web_sound, "$AL");

EM_JS(void, js_update_sound, (bool paused, bool muted), {
	for (const id in AL.contexts) {
		const context = AL.contexts[id];
		if (!context || (context.webPaused === paused && context.webMuted === muted)) continue;
		if (context.webPaused !== paused) context.audioCtx[paused ? 'suspend' : 'resume']();
		context.gain.gain.value = muted ? 0 : 1;
		context.webPaused = paused;
		context.webMuted = muted;
	}
});

EM_JS(void, js_close_sound, (int only), {
	for (const id in AL.contexts)
		if (!only || only === Number(id)) AL.contexts[id]?.audioCtx.close();
});

void	web_update_sound(void)
{
	js_update_sound(web_is_paused(), g_muted);
}

void	web_close_sound(void)
{
	js_close_sound(0);
}

EMSCRIPTEN_KEEPALIVE void	web_sound(int on)
{
	g_muted = !on;
	web_update_sound();
}

/* The game sets its volume when it opens a context: that must not end the silence. */
void	web_listenerf(ALenum param, ALfloat value)
{
	if (param == AL_GAIN && g_muted)
		value = 0;
	alListenerf(param, value);
}

/* Emscripten drops the context without closing it: one more would stay open after each game. */
void	web_destroy_context(ALCcontext *context)
{
	js_close_sound((int)context);
	alcDestroyContext(context);
}
