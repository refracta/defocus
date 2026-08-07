/*
 * Runtime language support for the unofficial web port.
 */

#include "language.h"

#include <fstream>
#include <map>
#include <string>
#include <string.h>
using namespace std;

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

static LANGUAGE_NAMES glbLanguage = LANGUAGE_ENGLISH;
static map<string, string> glbKoreanText;

static string
language_unescape(const string &src)
{
    string result;
    for (size_t i = 0; i < src.size(); i++)
    {
	if (src[i] != '\\' || i + 1 >= src.size())
	{
	    result += src[i];
	    continue;
	}

	char next = src[++i];
	switch (next)
	{
	    case 'n': result += '\n'; break;
	    case 'r': result += '\r'; break;
	    case 't': result += '\t'; break;
	    case '\\': result += '\\'; break;
	    default:
		result += '\\';
		result += next;
		break;
	}
    }
    return result;
}

static void
language_load_catalogue()
{
#ifdef __EMSCRIPTEN__
    const char *filename = "/language_ko.tsv";
#else
    const char *filename = "../language_ko.tsv";
#endif
    ifstream is(filename);
    string line;

    while (getline(is, line))
    {
	if (line.empty() || line[0] == '#')
	    continue;
	size_t tab = line.find('\t');
	if (tab == string::npos)
	    continue;
	string english = language_unescape(line.substr(0, tab));
	string korean = language_unescape(line.substr(tab + 1));
	if (!english.empty())
	    glbKoreanText[english] = korean;
    }
}

void
language_init()
{
    language_load_catalogue();

#ifdef __EMSCRIPTEN__
    int selected = MAIN_THREAD_EM_ASM_INT({
	try {
	    var requested = new URLSearchParams(location.search).get("lang");
	    if (requested === "ko") return 1;
	    if (requested === "en") return 0;
	} catch (error) {
	    console.warn("Could not read the Defocus language URL", error);
	}
	try {
	    var saved = localStorage.getItem("defocus-language");
	    if (saved === "ko") return 1;
	    if (saved === "en") return 0;
	} catch (error) {
	    console.warn("Could not read the Defocus language preference", error);
	}
	var browserLanguage = (navigator.language || "").toLowerCase();
	return browserLanguage.indexOf("ko") === 0 ? 1 : 0;
    });
    glbLanguage = selected ? LANGUAGE_KOREAN : LANGUAGE_ENGLISH;
    MAIN_THREAD_EM_ASM({
	if (globalThis.__defocusSetLanguage) {
	    globalThis.__defocusSetLanguage($0 ? "ko" : "en");
	}
    }, glbLanguage == LANGUAGE_KOREAN);
#else
    glbLanguage = LANGUAGE_ENGLISH;
#endif
}

LANGUAGE_NAMES
language_get()
{
    return glbLanguage;
}

bool
language_is_korean()
{
    return glbLanguage == LANGUAGE_KOREAN;
}

const char *
language_text(const char *english)
{
    if (!english || !language_is_korean())
	return english;

    map<string, string>::const_iterator found = glbKoreanText.find(english);
    if (found == glbKoreanText.end())
	return english;
    return found->second.c_str();
}

BUF
language_text(BUF english)
{
    BUF result;
    result.strcpy(language_text(english.buffer()));
    return result;
}

static unsigned int
language_utf8next(const char *&text)
{
    const unsigned char *src = (const unsigned char *) text;
    unsigned int c;

    if (!src || !*src)
	return 0;
    if (src[0] < 0x80)
    {
	c = src[0];
	text += 1;
    }
    else if ((src[0] & 0xe0) == 0xc0 && (src[1] & 0xc0) == 0x80)
    {
	c = ((src[0] & 0x1f) << 6) | (src[1] & 0x3f);
	text += 2;
	if (c < 0x80) c = 0xfffd;
    }
    else if ((src[0] & 0xf0) == 0xe0 &&
	     (src[1] & 0xc0) == 0x80 && (src[2] & 0xc0) == 0x80)
    {
	c = ((src[0] & 0x0f) << 12) | ((src[1] & 0x3f) << 6) |
	    (src[2] & 0x3f);
	text += 3;
	if (c < 0x800 || (c >= 0xd800 && c <= 0xdfff)) c = 0xfffd;
    }
    else if ((src[0] & 0xf8) == 0xf0 &&
	     (src[1] & 0xc0) == 0x80 && (src[2] & 0xc0) == 0x80 &&
	     (src[3] & 0xc0) == 0x80)
    {
	c = ((src[0] & 0x07) << 18) | ((src[1] & 0x3f) << 12) |
	    ((src[2] & 0x3f) << 6) | (src[3] & 0x3f);
	text += 4;
	if (c < 0x10000 || c > 0x10ffff) c = 0xfffd;
    }
    else
    {
	c = 0xfffd;
	text += 1;
    }
    return c;
}

static void
language_appendcodepoint(BUF &result, unsigned int c)
{
    if (c <= 0x7f)
    {
	result.append((char)c);
    }
    else if (c <= 0x7ff)
    {
	result.append((char)(0xc0 | (c >> 6)));
	result.append((char)(0x80 | (c & 0x3f)));
    }
    else if (c <= 0xffff)
    {
	result.append((char)(0xe0 | (c >> 12)));
	result.append((char)(0x80 | ((c >> 6) & 0x3f)));
	result.append((char)(0x80 | (c & 0x3f)));
    }
    else
    {
	result.append((char)(0xf0 | (c >> 18)));
	result.append((char)(0x80 | ((c >> 12) & 0x3f)));
	result.append((char)(0x80 | ((c >> 6) & 0x3f)));
	result.append((char)(0x80 | (c & 0x3f)));
    }
}

BUF
language_verb(const char *english)
{
    BUF result;
    const char *translated = language_text(english);
    if (!translated || !language_is_korean())
    {
	result.strcpy(translated);
	return result;
    }

    string value(translated);
    // Stative 있다/없다 forms are already natural plain declaratives.
    if ((value.size() >= strlen("있다") &&
	 value.compare(value.size() - strlen("있다"), strlen("있다"), "있다") == 0) ||
	(value.size() >= strlen("없다") &&
	 value.compare(value.size() - strlen("없다"), strlen("없다"), "없다") == 0))
    {
	result.strcpy(translated);
	return result;
    }

    const char *cursor = translated;
    const char *last = cursor;
    const char *previous = cursor;
    unsigned int lastCodepoint = 0;
    unsigned int previousCodepoint = 0;
    while (*cursor)
    {
	previous = last;
	previousCodepoint = lastCodepoint;
	last = cursor;
	lastCodepoint = language_utf8next(cursor);
    }

    if (lastCodepoint != 0xb2e4 || previousCodepoint < 0xac00 ||
	previousCodepoint > 0xd7a3)
    {
	result.strcpy(translated);
	return result;
    }

    unsigned int jong = (previousCodepoint - 0xac00) % 28;
    const char *copy = translated;
    while (copy < previous)
	result.append(*copy++);

    if (jong == 0)
    {
	// Add a final 니은: 가다 -> 간다.
	language_appendcodepoint(result, previousCodepoint + 4);
	result.strcat("다");
    }
    else if (jong == 8)
    {
	// Replace a final 리을 with 니은: 들다 -> 든다.
	language_appendcodepoint(result, previousCodepoint - 4);
	result.strcat("다");
    }
    else
    {
	// Keep the consonant-final stem: 먹다 -> 먹는다.
	language_appendcodepoint(result, previousCodepoint);
	result.strcat("는다");
    }
    return result;
}

static bool
language_has_final(unsigned int c, bool &rieul)
{
    rieul = false;
    if (c >= 0xac00 && c <= 0xd7a3)
    {
	unsigned int jong = (c - 0xac00) % 28;
	rieul = jong == 8;
	return jong != 0;
    }

    // Korean readings of decimal digits.
    if (c >= '0' && c <= '9')
    {
	static const bool finalByDigit[10] =
	    { true, true, false, true, false, false, true, true, true, false };
	rieul = c == '1' || c == '7' || c == '8';
	return finalByDigit[c - '0'];
    }

    return false;
}

BUF
language_resolve_particles(const char *text)
{
    BUF result;
    if (!text)
	return result;
    if (!language_is_korean())
    {
	result.strcpy(text);
	return result;
    }

    unsigned int previous = 0;
    while (*text)
    {
	bool rieul = false;
	bool final = language_has_final(previous, rieul);
	const char *replacement = 0;
	size_t markerLength = 0;

	if (!strncmp(text, "이(가)", strlen("이(가)")))
	{
	    replacement = final ? "이" : "가";
	    markerLength = strlen("이(가)");
	}
	else if (!strncmp(text, "을(를)", strlen("을(를)")))
	{
	    replacement = final ? "을" : "를";
	    markerLength = strlen("을(를)");
	}
	else if (!strncmp(text, "은(는)", strlen("은(는)")))
	{
	    replacement = final ? "은" : "는";
	    markerLength = strlen("은(는)");
	}
	else if (!strncmp(text, "과(와)", strlen("과(와)")))
	{
	    replacement = final ? "과" : "와";
	    markerLength = strlen("과(와)");
	}
	else if (!strncmp(text, "(으)로", strlen("(으)로")))
	{
	    replacement = final && !rieul ? "으로" : "로";
	    markerLength = strlen("(으)로");
	}

	if (replacement)
	{
	    result.strcat(replacement);
	    text += markerLength;
	    continue;
	}

	const char *start = text;
	unsigned int current = language_utf8next(text);
	while (start < text)
	    result.append(*start++);
	if (current != ' ' && current != '\t' && current != '\r' &&
	    current != '\n' && current != '"' && current != '\'' &&
	    current != ')' && current != ']' && current != '}')
	    previous = current;
    }
    return result;
}
