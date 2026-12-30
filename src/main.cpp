#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace {

constexpr int kPathId = 100;
constexpr int kEditorId = 101;
constexpr int kSaveId = 102;
constexpr int kSaveAsId = 103;
constexpr int kClearId = 104;
constexpr int kStatusId = 105;
constexpr int kFileLabelId = 106;
constexpr int kMargin = 16;
constexpr int kControlHeight = 28;

HWND g_path = nullptr;
HWND g_editor = nullptr;
HWND g_status = nullptr;

std::wstring control_text(HWND control) {
    const int length = GetWindowTextLengthW(control);
    std::wstring text(static_cast<std::size_t>(length) + 1, L'\0');
    const int copied = GetWindowTextW(control, text.data(), length + 1);
    text.resize(static_cast<std::size_t>(copied));
    return text;
}

void update_status() {
    const std::wstring text = control_text(g_editor);
    std::size_t lines = text.empty() ? 0 : 1;
    for (wchar_t character : text) {
        if (character == L'\n') {
            ++lines;
        }
    }

    const std::wstring status =
        std::to_wstring(lines) + L" lines | " +
        std::to_wstring(text.size()) + L" chars";
    SetWindowTextW(g_status, status.c_str());
}

bool save_document(const std::wstring& requested_path) {
    const HWND owner = GetParent(g_editor);
    if (requested_path.empty()) {
        MessageBoxW(owner, L"Enter a file name first.", L"HTML Editor",
                    MB_OK | MB_ICONWARNING);
        return false;
    }

    std::filesystem::path path(requested_path);
    if (path.extension().empty()) {
        path += L".html";
    }

    std::error_code error;
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, error);
        if (error) {
            MessageBoxW(owner, L"Could not create the output folder.",
                        L"HTML Editor", MB_OK | MB_ICONERROR);
            return false;
        }
    }

    const std::wstring html = control_text(g_editor);
    std::string utf8;
    if (!html.empty()) {
        const int byte_count = WideCharToMultiByte(
            CP_UTF8, WC_ERR_INVALID_CHARS, html.data(),
            static_cast<int>(html.size()), nullptr, 0, nullptr, nullptr);
        if (byte_count == 0) {
            MessageBoxW(owner, L"Could not encode the HTML as UTF-8.",
                        L"HTML Editor", MB_OK | MB_ICONERROR);
            return false;
        }

        utf8.resize(static_cast<std::size_t>(byte_count));
        if (WideCharToMultiByte(
                CP_UTF8, WC_ERR_INVALID_CHARS, html.data(),
                static_cast<int>(html.size()), utf8.data(), byte_count,
                nullptr, nullptr) == 0) {
            MessageBoxW(owner, L"Could not encode the HTML as UTF-8.",
                        L"HTML Editor", MB_OK | MB_ICONERROR);
            return false;
        }
    }

    std::ofstream output(path, std::ios::binary);
    if (!output) {
        MessageBoxW(owner, L"Could not open the file for writing.",
                    L"HTML Editor", MB_OK | MB_ICONERROR);
        return false;
    }

    output.write(utf8.data(), static_cast<std::streamsize>(utf8.size()));
    if (!output) {
        MessageBoxW(owner, L"Could not finish writing the file.",
                    L"HTML Editor", MB_OK | MB_ICONERROR);
        return false;
    }

    if (path != std::filesystem::path(requested_path)) {
        SetWindowTextW(g_path, path.c_str());
    }
    MessageBoxW(owner, L"HTML file saved.", L"HTML Editor",
                MB_OK | MB_ICONINFORMATION);
    return true;
}

void save_as(HWND owner) {
    std::vector<wchar_t> filename(32768, L'\0');
    const std::wstring current_path = control_text(g_path);
    if (!current_path.empty()) {
        const std::size_t copy_length =
            (current_path.size() < filename.size() - 1)
                ? current_path.size()
                : filename.size() - 1;
        current_path.copy(filename.data(), copy_length);
    } else {
        const wchar_t default_name[] = L"index.html";
        std::copy(std::begin(default_name), std::end(default_name),
                  filename.begin());
    }

    const wchar_t filter[] =
        L"HTML files (*.html;*.htm)\0*.html;*.htm\0All files (*.*)\0*.*\0\0";
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = filter;
    dialog.lpstrFile = filename.data();
    dialog.nMaxFile = static_cast<DWORD>(filename.size());
    dialog.lpstrDefExt = L"html";
    dialog.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;

    if (GetSaveFileNameW(&dialog)) {
        SetWindowTextW(g_path, filename.data());
        save_document(filename.data());
    }
}

void layout_controls(HWND window) {
    RECT client{};
    GetClientRect(window, &client);
    const int width = client.right - client.left;
    const int height = client.bottom - client.top;
    const int button_width = 92;
    const int button_gap = 8;
    const int path_top = 42;
    const int editor_top = 82;
    const int status_height = 24;
    const int path_width =
        width - (kMargin * 2) - (button_width * 3) - (button_gap * 3);

    MoveWindow(GetDlgItem(window, kFileLabelId), kMargin, 16, 120, 20, TRUE);
    MoveWindow(GetDlgItem(window, kPathId), kMargin, path_top, path_width,
               kControlHeight, TRUE);
    MoveWindow(GetDlgItem(window, kSaveId),
               kMargin + path_width + button_gap, path_top, button_width,
               kControlHeight, TRUE);
    MoveWindow(GetDlgItem(window, kSaveAsId),
               kMargin + path_width + button_gap * 2 + button_width,
               path_top, button_width, kControlHeight, TRUE);
    MoveWindow(GetDlgItem(window, kClearId),
               kMargin + path_width + button_gap * 3 + button_width * 2,
               path_top, button_width, kControlHeight, TRUE);
    MoveWindow(g_editor, kMargin, editor_top,
               width - kMargin * 2,
               height - editor_top - status_height - kMargin, TRUE);
    MoveWindow(g_status, kMargin, height - status_height - 6,
               width - kMargin * 2, status_height, TRUE);
}

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam,
                             LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        const HINSTANCE instance =
            reinterpret_cast<LPCREATESTRUCTW>(lparam)->hInstance;
        const DWORD child_style = WS_CHILD | WS_VISIBLE;

        HWND file_label = CreateWindowExW(
            0, L"STATIC", L"HTML file", child_style, kMargin, 16, 120, 20,
            window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kFileLabelId)),
            instance, nullptr);
        g_path = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", L"index.html",
            child_style | WS_TABSTOP | ES_AUTOHSCROLL, 0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kPathId)),
            instance, nullptr);
        CreateWindowExW(
            0, L"BUTTON", L"Save",
            child_style | WS_TABSTOP | BS_PUSHBUTTON, 0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kSaveId)),
            instance, nullptr);
        CreateWindowExW(
            0, L"BUTTON", L"Save As...",
            child_style | WS_TABSTOP | BS_PUSHBUTTON, 0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kSaveAsId)),
            instance, nullptr);
        CreateWindowExW(
            0, L"BUTTON", L"Clear",
            child_style | WS_TABSTOP | BS_PUSHBUTTON, 0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kClearId)),
            instance, nullptr);
        g_editor = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", L"",
            child_style | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL |
                ES_WANTRETURN | WS_VSCROLL,
            0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kEditorId)),
            instance, nullptr);
        g_status = CreateWindowExW(
            0, L"STATIC", L"0 lines | 0 chars", child_style, 0, 0, 0, 0,
            window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kStatusId)),
            instance, nullptr);

        const HFONT font =
            static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        for (int id : {kPathId, kEditorId, kSaveId, kSaveAsId, kClearId,
                       kStatusId}) {
            SendMessageW(GetDlgItem(window, id), WM_SETFONT,
                         reinterpret_cast<WPARAM>(font), TRUE);
        }
        SendMessageW(file_label, WM_SETFONT, reinterpret_cast<WPARAM>(font),
                     TRUE);
        SendMessageW(g_editor, EM_SETLIMITTEXT,
                     static_cast<WPARAM>(0x7FFFFFFE), 0);
        layout_controls(window);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        auto* limits = reinterpret_cast<MINMAXINFO*>(lparam);
        limits->ptMinTrackSize.x = 700;
        limits->ptMinTrackSize.y = 420;
        return 0;
    }
    case WM_SIZE:
        layout_controls(window);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case kEditorId:
            if (HIWORD(wparam) == EN_CHANGE) {
                update_status();
            }
            return 0;
        case kSaveId:
            save_document(control_text(g_path));
            return 0;
        case kSaveAsId:
            save_as(window);
            return 0;
        case kClearId:
            SetWindowTextW(g_editor, L"");
            SetFocus(g_editor);
            return 0;
        default:
            break;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        break;
    }

    return DefWindowProcW(window, message, wparam, lparam);
}

} // namespace

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show_command) {
    const wchar_t class_name[] = L"HtmlEditorWindow";
    WNDCLASSEXW window_class{};
    window_class.cbSize = sizeof(window_class);
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.hbrBackground =
        reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    window_class.lpszClassName = class_name;

    if (!RegisterClassExW(&window_class)) {
        MessageBoxW(nullptr, L"Could not register the application window.",
                    L"HTML Editor", MB_OK | MB_ICONERROR);
        return 1;
    }

    HWND window = CreateWindowExW(
        0, class_name, L"HTML Editor", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 960, 680, nullptr, nullptr,
        instance, nullptr);
    if (!window) {
        MessageBoxW(nullptr, L"Could not create the application window.",
                    L"HTML Editor", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(window, show_command);
    UpdateWindow(window);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
