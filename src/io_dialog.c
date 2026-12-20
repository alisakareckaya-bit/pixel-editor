#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>


static bool dialog(char *out, size_t cap, const char *filter, const char *defExt, bool save)
{
    char file[1024] = "";
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = filter;
    ofn.lpstrFile   = file;
    ofn.nMaxFile    = (DWORD)sizeof(file);
    ofn.lpstrDefExt = defExt;
    ofn.Flags = save ? (OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR)
                     : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR);

    BOOL ok = save ? GetSaveFileNameA(&ofn) : GetOpenFileNameA(&ofn);
    if (!ok) return false;

    strncpy(out, file, cap - 1);
    out[cap - 1] = '\0';
    return true;
}

bool io_dialog_save_png(char *out, size_t cap)
{
    return dialog(out, cap, "PNG image\0*.png\0All files\0*.*\0", "png", true);
}

bool io_dialog_open_png(char *out, size_t cap)
{
    return dialog(out, cap, "PNG image\0*.png\0All files\0*.*\0", "png", false);
}

bool io_dialog_save_gif(char *out, size_t cap)
{
    return dialog(out, cap, "GIF animation\0*.gif\0All files\0*.*\0", "gif", true);
}