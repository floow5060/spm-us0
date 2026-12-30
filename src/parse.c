/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/parse.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

typedef struct
{
    const char * text;
    s32 start[10];
    s32 end[10];
    s32 depth;
} ParseWork;
SIZE_ASSERT(ParseWork, 0x58)

// US0 expects terminated text and balanced tags within the ten stack levels.
static ParseWork work;
static char tagBuffer[128];

const char * getTag(const char * text, s32 startIdx, s32 endIdx);

void parseInit(const char * text, u32 length)
{
    work.text = text;
    work.depth = 0;
    work.start[0] = 0;
    work.end[0] = (s32) length;
}

const char * getTag(const char * text, s32 startIdx, s32 endIdx)
{
    char * dest = tagBuffer;
    s32 count = 0;
    for (s32 i = startIdx; i < endIdx; i++)
    {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\n' && text[i] != '\r')
        {
            *dest++ = text[i];
            count++;
        }
        if (count >= 127 || text[i] == '>')
            break;
    }
    tagBuffer[count] = '\0';
    return tagBuffer;
}

bool parsePush(const char * tag)
{
    s32 i = work.start[work.depth];
    s32 n = work.end[work.depth];
    const char * text = work.text;
    enum { SEARCHING, INSIDE_TAG, FOUND } state;
    s32 start;
    s32 end;
    s32 depth = 0;
    state = SEARCHING;
    for (; i < n; i++)
    {
        if (text[i] != '<')
            continue;
        if (text[i + 1] == '/')
        {
            depth--;
            if (state == INSIDE_TAG && depth == 0)
            {
                for (; i < n; i++)
                {
                    if (text[i] == '>')
                    {
                        i++;
                        break;
                    }
                }
                SPM_ASSERT_(120, i<=n, "end tag 終端がおかしい？")
                end = i;
                state = FOUND;
                break;
            }
        }
        else
        {
            if (state == SEARCHING && depth == 0 && strcmp(getTag(text, i, n), tag) == 0)
            {
                for (; i < n; i++)
                {
                    if (text[i] == '>')
                        break;
                }
                SPM_ASSERT_(140, i<n, "start tag 終端がおかしい？")
                state = INSIDE_TAG;
                start = i + 1;
            }
            depth++;
        }
    }
    if (state != FOUND)
        return false;
    s32 level = ++work.depth;
    work.start[level] = start;
    work.end[level] = end;
    return true;
}

void parsePop()
{
    work.depth--;
}

void parsePopNext()
{
    work.depth--;
    s32 next = work.depth + 1;
    work.start[work.depth] = work.end[next];
}

// NOT_DECOMPILED parseGet1Next

bool parseTagGet1(const char * tag, s32 type, void * ret)
{
    if (parsePush(tag))
    {
        bool result = parseGet1Next(type, ret);
        parsePop();
        return result;
    }
    return false;
}

}
