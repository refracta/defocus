/*
 * Runtime language support for the unofficial web port.
 *
 * The original release remains English.  The web build can select Korean
 * before the game starts and loads a parallel narrative database.
 */

#ifndef __language__
#define __language__

#include "buf.h"

enum LANGUAGE_NAMES
{
    LANGUAGE_ENGLISH,
    LANGUAGE_KOREAN,
    NUM_LANGUAGES
};

void language_init();
LANGUAGE_NAMES language_get();
bool language_is_korean();

// Translate one complete UI string.  Unknown strings deliberately fall back
// to English so an incomplete catalogue never hides information.
const char *language_text(const char *english);

// Owning overload for text which already lives in a BUF.  This is also the
// safe way to translate a BUF in place: language_text(const char *) may return
// its input pointer when a catalogue entry is missing.
BUF language_text(BUF english);

// Turn a translated Korean dictionary-form verb into the plain declarative
// form used by the event log (치다 -> 친다, 먹다 -> 먹는다).
BUF language_verb(const char *english);

// Korean templates use readable particle markers such as 이(가), 을(를),
// 은(는), 과(와), and (으)로.  Resolve those markers from the final
// Unicode codepoint of the preceding word.
BUF language_resolve_particles(const char *text);
inline BUF language_resolve_particles(BUF text)
{ return language_resolve_particles(text.buffer()); }

#endif
