#define NOMINMAX
#include <windows.h>
#ifdef OUT
#undef OUT
#endif
#ifdef IN
#undef IN
#endif
#include <array>
#include <cctype>
#include <memory>
#include <string>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include "Misere_Tic_Tac_Toe.h"
#include "SUS_Game.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "Tic_tac_toe_4x4.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "5x5_Tic-Tac-Toe.h"
#include "Word_Tic_Tac_Toe.h"
#include "Four_In_A_Row.h"
#include "Numerical_Tic_Tac_Toe.h"

namespace {
    constexpr int IDC_GAME_COMBO = 10;
    constexpr int IDC_BTN_AI = 11;
    constexpr int IDC_BTN_2P = 12;
    constexpr int IDC_INPUT_EDIT = 13;
    constexpr int IDC_CELL_BASE = 100; // 100..148 (7x7)

    // Modern dark-slate palette
    const COLORREF COL_BG = RGB(18, 22, 34);
    const COLORREF COL_PANEL = RGB(28, 34, 51);
    const COLORREF COL_CELL = RGB(36, 44, 66);
    const COLORREF COL_CELL_BORDER = RGB(58, 70, 102);
    const COLORREF COL_CELL_SEL = RGB(30, 58, 95);
    const COLORREF COL_BTN_PRIMARY = RGB(37, 99, 235);
    const COLORREF COL_BTN_SEC = RGB(51, 65, 85);
    const COLORREF COL_TEXT = RGB(241, 245, 249);
    const COLORREF COL_MUTED = RGB(148, 163, 184);
    const COLORREF COL_CYAN = RGB(56, 189, 248);
    const COLORREF COL_CORAL = RGB(251, 113, 133);
    const COLORREF COL_MINT = RGB(52, 211, 153);

    HBRUSH g_brBg = nullptr;
    HBRUSH g_brPanel = nullptr;
    HBRUSH g_brCell = nullptr;

    HFONT g_fontTitle = nullptr;
    HFONT g_fontUI = nullptr;
    HFONT g_fontCell = nullptr;

    HWND g_combo = nullptr;
    HWND g_btnAI = nullptr;
    HWND g_btn2P = nullptr;
    HWND g_statusText = nullptr;
    HWND g_hintText = nullptr;
    HWND g_inputLabel = nullptr;
    HWND g_inputEdit = nullptr;
    HWND g_cells[7][7]{};

    std::unique_ptr<bgf::GameEngine<char>> g_game;
    int g_gameIndex = 0;
    bool g_vsAI = true;
    int g_rows = 3;
    int g_cols = 3;
    int g_selR = -1;
    int g_selC = -1;

    const char* GAME_NAMES[12] = {
        "1. Classic X-O (3x3)",
        "2. Infinity Tic-Tac-Toe (3x3)",
        "3. Memory Tic-Tac-Toe (3x3)",
        "4. Misere Tic-Tac-Toe (3x3)",
        "5. SUS Game (3x3)",
        "6. Pyramid Tic-Tac-Toe (3x5)",
        "7. 4x4 Sliding Tic-Tac-Toe",
        "8. Diamond Tic-Tac-Toe (7x7)",
        "9. 5x5 Tic-Tac-Toe (5x5)",
        "10. Word Tic-Tac-Toe (3x3)",
        "11. Four-in-a-row (6x7)",
        "12. Numerical Tic-Tac-Toe (3x3)"
    };

    bool IsWordGame() { return g_gameIndex == 9; }
    bool IsNumericalGame() { return g_gameIndex == 11; }
    bool IsSlidingGame() { return g_gameIndex == 6; }

    bool IsBlockedShapeCell(int r, int c) {
        if (g_gameIndex == 5) { // Pyramid 3x5
            if (r == 0 && c != 2) return true;
            if (r == 1 && (c < 1 || c > 3)) return true;
        }
        if (g_gameIndex == 7) { // Diamond 7x7
            int dist = (r > 3 ? r - 3 : 3 - r) + (c > 3 ? c - 3 : 3 - c);
            if (dist > 3) return true;
        }
        return false;
    }

    std::string GetHintForCurrentState() {
        if (!g_game) return "";
        if (IsWordGame()) return "Type a letter (A-Z) above, then click an empty cell.";
        if (IsNumericalGame()) {
            bool evenTurn = ((g_game->get_current_player().get_symbol() - '0') % 2 == 0);
            return evenTurn ? "Enter an EVEN digit {2,4,6,8}, then click a cell."
                            : "Enter an ODD digit {1,3,5,7,9}, then click a cell.";
        }
        if (IsSlidingGame()) {
            return (g_selR == -1) ? "Click one of your pieces to select it."
                                  : "Selected (" + std::to_string(g_selR) + "," + std::to_string(g_selC) + ") - click adjacent empty cell.";
        }
        if (g_gameIndex == 10) return "Click any column to drop your piece to the bottom.";
        return "Click any empty cell to place your mark.";
    }

    void UpdateScreen(HWND hwnd) {
        if (!g_game) return;
        const auto matrix = g_game->get_board().get_display_matrix();
        bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 7; ++c) {
                if (r < g_rows && c < g_cols && !IsBlockedShapeCell(r, c)) {
                    char ch = matrix[r][c];
                    char label[2] = { ch, '\0' };
                    SetWindowTextA(g_cells[r][c], label);
                    EnableWindow(g_cells[r][c], !isOver);
                    InvalidateRect(g_cells[r][c], nullptr, TRUE);
                }
            }
        }

        if (isOver) {
            std::string msg = g_game->get_status_message();
            SetWindowTextA(g_statusText, msg.c_str());
            SetWindowTextA(g_hintText, "Game finished! Click a mode button above to play again.");
            MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
        } else {
            const auto& cur = g_game->get_current_player();
            std::string modeTag = g_vsAI ? "  [vs AI]" : "  [2 Players]";
            std::string turn = "Turn: " + cur.get_name() + " (" + std::string(1, cur.get_symbol()) + ")" + modeTag;
            SetWindowTextA(g_statusText, turn.c_str());
            SetWindowTextA(g_hintText, GetHintForCurrentState().c_str());
        }
        InvalidateRect(g_btnAI, nullptr, TRUE);
        InvalidateRect(g_btn2P, nullptr, TRUE);
    }

    void LayoutBoardAndWindow(HWND hwnd) {
        int cellSize = 84;
        if (g_rows >= 5 || g_cols >= 5) cellSize = 68;
        if (g_rows >= 6 || g_cols >= 7) cellSize = 58;
        int gap = 6;

        int gridW = g_cols * cellSize + (g_cols - 1) * gap;
        int gridH = g_rows * cellSize + (g_rows - 1) * gap;
        int winW = (gridW + 48 < 450) ? 450 : (gridW + 48);

        bool needInput = IsWordGame() || IsNumericalGame();
        int topOffset = needInput ? 186 : 150;
        int winH = topOffset + gridH + 56;

        // Center grid horizontally
        int startX = (winW - 16 - gridW) / 2;
        if (startX < 16) startX = 16;

        // Resize top controls cleanly
        int innerW = winW - 56;
        MoveWindow(g_combo, 20, 16, innerW, 240, TRUE);
        int halfW = (innerW - 12) / 2;
        MoveWindow(g_btnAI, 20, 52, halfW, 34, TRUE);
        MoveWindow(g_btn2P, 20 + halfW + 12, 52, halfW, 34, TRUE);
        MoveWindow(g_statusText, 20, 96, innerW, 24, TRUE);
        MoveWindow(g_hintText, 20, 122, innerW, 20, TRUE);

        ShowWindow(g_inputLabel, needInput ? SW_SHOW : SW_HIDE);
        ShowWindow(g_inputEdit, needInput ? SW_SHOW : SW_HIDE);
        if (needInput) {
            SetWindowTextA(g_inputLabel, IsWordGame() ? "Letter (A-Z):" : "Number (1-9):");
            MoveWindow(g_inputLabel, 20, 150, 110, 24, TRUE);
            MoveWindow(g_inputEdit, 134, 148, 60, 26, TRUE);
            SetWindowTextA(g_inputEdit, "");
        }

        // Show/hide grid cells
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 7; ++c) {
                if (r < g_rows && c < g_cols && !IsBlockedShapeCell(r, c)) {
                    int x = startX + c * (cellSize + gap);
                    int y = topOffset + r * (cellSize + gap);
                    MoveWindow(g_cells[r][c], x, y, cellSize, cellSize, TRUE);
                    ShowWindow(g_cells[r][c], SW_SHOW);
                } else {
                    ShowWindow(g_cells[r][c], SW_HIDE);
                }
            }
        }

        // Resize outer window frame
        RECT rc = { 0, 0, winW - 16, winH - 39 };
        AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, FALSE);
        SetWindowPos(hwnd, nullptr, 0, 0, rc.right - rc.left, rc.bottom - rc.top,
                     SWP_NOMOVE | SWP_NOZORDER);
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    void StartGame(HWND hwnd, int gameIndex, bool vsAI) {
        g_gameIndex = gameIndex;
        g_vsAI = vsAI;
        g_selR = -1;
        g_selC = -1;

        std::shared_ptr<bgf::Board<char>> board;
        char s1 = 'X', s2 = 'O';
        std::string n1 = "Player 1", n2 = vsAI ? "Computer" : "Player 2";
        std::shared_ptr<bgf::Player<char>> p2;

        switch (gameIndex) {
        case 0: // Classic XO
            board = std::make_shared<XOBoard>();
            if (vsAI) p2 = std::make_shared<XOMinimaxPlayer>("Smart AI", s2);
            break;
        case 1: // Infinity
            board = std::make_shared<InfinityBoard>();
            if (vsAI) p2 = std::make_shared<InfinityMinimaxPlayer>("Smart AI", s2);
            break;
        case 2: // Memory
            board = std::make_shared<Memory_Tic_Tac_ToeBoard>();
            if (vsAI) p2 = std::make_shared<Memory_Tic_Tac_ToeMinimaxPlayer>("Smart AI", s2);
            break;
        case 3: // Misere
            board = std::make_shared<Misere_Tic_Tac_ToeBoard>();
            if (vsAI) p2 = std::make_shared<Misere_Tic_Tac_ToeMinimaxPlayer>("Smart AI", s2);
            break;
        case 4: // SUS
            s1 = 'S'; s2 = 'U';
            board = std::make_shared<SUSboard>();
            if (vsAI) p2 = std::make_shared<SUSMinimaxPlayer>("Smart AI", s2);
            break;
        case 5: // Pyramid
            board = std::make_shared<PyramidBoard>();
            if (vsAI) p2 = std::make_shared<PyramidMinimaxPlayer>("Smart AI", s2);
            break;
        case 6: // 4x4
            board = std::make_shared<T4Board>();
            if (vsAI) p2 = std::make_shared<T4MinimaxPlayer>("Smart AI", s2);
            break;
        case 7: // Diamond
            board = std::make_shared<Diamond_Tic_Tac_ToeBoard>();
            if (vsAI) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", s2);
            break;
        case 8: // 5x5
            board = std::make_shared<FivebyFiveBoard>();
            if (vsAI) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", s2);
            break;
        case 9: // Word
            s1 = '1'; s2 = '2';
            board = std::make_shared<WordBoard>();
            if (vsAI) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", s2);
            break;
        case 10: // Four-in-a-row
            board = std::make_shared<FourInARowBoard>();
            if (vsAI) p2 = std::make_shared<FourInARowMinimaxPlayer>("Smart AI", s2);
            break;
        case 11: // Numerical
        default:
            s1 = '1'; s2 = '2';
            n1 = "Player 1 (Odds)";
            n2 = vsAI ? "Random Bot (Evens)" : "Player 2 (Evens)";
            board = std::make_shared<Numerical_Tic_Tac_ToeBoard>();
            if (vsAI) p2 = std::make_shared<bgf::RandomPlayer<char>>(n2, s2);
            break;
        }

        auto p1 = std::make_shared<bgf::Player<char>>(n1, s1, bgf::PlayerType::HUMAN);
        if (!p2) {
            p2 = std::make_shared<bgf::Player<char>>(n2, s2, bgf::PlayerType::HUMAN);
        }

        g_rows = board->get_rows();
        g_cols = board->get_columns();
        g_game = std::make_unique<bgf::GameEngine<char>>(board, std::array{ p1, p2 }, nullptr);

        LayoutBoardAndWindow(hwnd);
        UpdateScreen(hwnd);
    }

    void DrawOwnerButton(const DRAWITEMSTRUCT* dis) {
        HDC hdc = dis->hDC;
        RECT rc = dis->rcItem;
        bool pressed = (dis->itemState & ODS_SELECTED) != 0;

        if (dis->CtlID == IDC_BTN_AI || dis->CtlID == IDC_BTN_2P) {
            bool isActive = (dis->CtlID == IDC_BTN_AI) ? g_vsAI : !g_vsAI;
            COLORREF bg = isActive ? COL_BTN_PRIMARY : COL_BTN_SEC;
            if (pressed) bg = RGB(30, 64, 175);

            HBRUSH br = CreateSolidBrush(bg);
            FillRect(hdc, &rc, br);
            DeleteObject(br);

            HPEN pen = CreatePen(PS_SOLID, isActive ? 2 : 1, isActive ? COL_CYAN : COL_CELL_BORDER);
            HPEN oldPen = (HPEN)SelectObject(hdc, pen);
            HBRUSH oldBr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
            Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(hdc, oldBr);
            SelectObject(hdc, oldPen);
            DeleteObject(pen);

            char buf[64]{};
            GetWindowTextA(dis->hwndItem, buf, 64);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, COL_TEXT);
            SelectObject(hdc, g_fontUI);
            DrawTextA(hdc, buf, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            return;
        }

        // Board cell
        int idx = static_cast<int>(dis->CtlID) - IDC_CELL_BASE;
        int r = idx / 7;
        int c = idx % 7;

        bool selected = (IsSlidingGame() && r == g_selR && c == g_selC);
        COLORREF fill = selected ? COL_CELL_SEL : COL_CELL;
        if (pressed) fill = RGB(51, 65, 85);

        HBRUSH br = CreateSolidBrush(fill);
        FillRect(hdc, &rc, br);
        DeleteObject(br);

        HPEN pen = CreatePen(PS_SOLID, selected ? 2 : 1, selected ? COL_CYAN : COL_CELL_BORDER);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBr = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
        SelectObject(hdc, oldBr);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);

        char text[4]{};
        GetWindowTextA(dis->hwndItem, text, 4);
        char ch = text[0];

        COLORREF fg = COL_TEXT;
        if (ch == 'X' || ch == 'S') fg = COL_CYAN;
        else if (ch == 'O' || ch == 'U') fg = COL_CORAL;
        else if (ch == '#') fg = COL_MUTED;
        else if (std::isdigit(static_cast<unsigned char>(ch))) {
            fg = ((ch - '0') % 2 == 1) ? COL_CYAN : COL_CORAL;
        } else if (std::isalpha(static_cast<unsigned char>(ch))) {
            fg = COL_MINT;
        }

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, fg);
        SelectObject(hdc, g_fontCell);
        DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    void HandleCellClick(HWND hwnd, int r, int c) {
        if (!g_game || g_game->get_status() != bgf::GameStatus::IN_PROGRESS) return;

        char curSym = g_game->get_current_player().get_symbol();

        if (IsSlidingGame()) {
            const auto& mat = g_game->get_board().get_board_matrix();
            if (g_selR == -1) {
                if (mat[r][c] == curSym) {
                    g_selR = r;
                    g_selC = c;
                    UpdateScreen(hwnd);
                }
                return;
            }
            if (r == g_selR && c == g_selC) {
                g_selR = -1;
                g_selC = -1;
                UpdateScreen(hwnd);
                return;
            }
            if (mat[r][c] == curSym) {
                g_selR = r;
                g_selC = c;
                UpdateScreen(hwnd);
                return;
            }
            if (g_game->submit_move(bgf::Move<char>(r, c, curSym, g_selR, g_selC))) {
                g_selR = -1;
                g_selC = -1;
                g_game->step_ai();
                UpdateScreen(hwnd);
            }
            return;
        }

        char moveSym = curSym;
        if (IsWordGame() || IsNumericalGame()) {
            char buf[8]{};
            GetWindowTextA(g_inputEdit, buf, 8);
            char ch = buf[0];
            if (IsWordGame()) {
                if (!std::isalpha(static_cast<unsigned char>(ch))) {
                    SetWindowTextA(g_hintText, "Please type a valid letter (A-Z) in the box first!");
                    SetFocus(g_inputEdit);
                    return;
                }
                moveSym = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            } else {
                if (ch < '1' || ch > '9') {
                    SetWindowTextA(g_hintText, "Please type a digit (1-9) in the box first!");
                    SetFocus(g_inputEdit);
                    return;
                }
                bool wantEven = ((curSym - '0') % 2 == 0);
                if (((ch - '0') % 2 == 0) != wantEven) {
                    SetWindowTextA(g_hintText, wantEven ? "You must enter an EVEN digit {2,4,6,8}!"
                                                        : "You must enter an ODD digit {1,3,5,7,9}!");
                    SetFocus(g_inputEdit);
                    return;
                }
                moveSym = ch;
            }
        }

        if (g_game->submit_move(bgf::Move<char>(r, c, moveSym))) {
            if (IsWordGame() || IsNumericalGame()) SetWindowTextA(g_inputEdit, "");
            g_game->step_ai();
            UpdateScreen(hwnd);
        }
    }
} // namespace

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_brBg = CreateSolidBrush(COL_BG);
        g_brPanel = CreateSolidBrush(COL_PANEL);
        g_brCell = CreateSolidBrush(COL_CELL);

        g_fontTitle = CreateFontA(20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_fontUI = CreateFontA(16, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_fontCell = CreateFontA(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_btnAI = CreateWindowA("BUTTON", "New: Human vs AI",
                                WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                20, 52, 190, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_AI, nullptr, nullptr);
        g_btn2P = CreateWindowA("BUTTON", "New: 2 Players",
                                WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                222, 52, 190, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_2P, nullptr, nullptr);

        g_combo = CreateWindowA("COMBOBOX", "",
                                WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS | CBS_DROPDOWNLIST | WS_VSCROLL,
                                20, 16, 400, 240, hwnd, (HMENU)(INT_PTR)IDC_GAME_COMBO, nullptr, nullptr);
        SendMessageA(g_combo, WM_SETFONT, (WPARAM)g_fontUI, TRUE);
        for (int i = 0; i < 12; ++i) {
            SendMessageA(g_combo, CB_ADDSTRING, 0, (LPARAM)GAME_NAMES[i]);
        }
        SendMessageA(g_combo, CB_SETCURSEL, 0, 0);

        g_statusText = CreateWindowA("STATIC", "Turn: Player 1",
                                     WS_VISIBLE | WS_CHILD | SS_CENTER,
                                     20, 96, 400, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_fontTitle, TRUE);

        g_hintText = CreateWindowA("STATIC", "",
                                   WS_VISIBLE | WS_CHILD | SS_CENTER,
                                   20, 122, 400, 20, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_hintText, WM_SETFONT, (WPARAM)g_fontUI, TRUE);

        g_inputLabel = CreateWindowA("STATIC", "Input:",
                                     WS_CHILD | SS_LEFT,
                                     20, 150, 110, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_inputLabel, WM_SETFONT, (WPARAM)g_fontUI, TRUE);

        g_inputEdit = CreateWindowA("EDIT", "",
                                    WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE,
                                    134, 148, 60, 26, hwnd, (HMENU)(INT_PTR)IDC_INPUT_EDIT, nullptr, nullptr);
        SendMessageA(g_inputEdit, WM_SETFONT, (WPARAM)g_fontUI, TRUE);
        SendMessageA(g_inputEdit, EM_SETLIMITTEXT, 1, 0);

        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 7; ++c) {
                int id = IDC_CELL_BASE + r * 7 + c;
                g_cells[r][c] = CreateWindowA("BUTTON", " ",
                                              WS_CHILD | BS_OWNERDRAW,
                                              0, 0, 60, 60, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
            }
        }

        StartGame(hwnd, 0, true);
        return 0;
    }

    case WM_DRAWITEM:
        DrawOwnerButton(reinterpret_cast<const DRAWITEMSTRUCT*>(lParam));
        return TRUE;

    case WM_CTLCOLORSTATIC: {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        HWND ctrl = reinterpret_cast<HWND>(lParam);
        SetBkColor(hdc, COL_BG);
        SetTextColor(hdc, (ctrl == g_hintText) ? COL_MUTED : COL_TEXT);
        return reinterpret_cast<LRESULT>(g_brBg);
    }

    case WM_CTLCOLOREDIT: {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        SetBkColor(hdc, COL_PANEL);
        SetTextColor(hdc, COL_MINT);
        return reinterpret_cast<LRESULT>(g_brPanel);
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);

        if (id == IDC_GAME_COMBO && code == CBN_SELCHANGE) {
            int sel = static_cast<int>(SendMessageA(g_combo, CB_GETCURSEL, 0, 0));
            if (sel >= 0 && sel < 12) StartGame(hwnd, sel, g_vsAI);
            return 0;
        }
        if (id == IDC_BTN_AI) {
            StartGame(hwnd, g_gameIndex, true);
            return 0;
        }
        if (id == IDC_BTN_2P) {
            StartGame(hwnd, g_gameIndex, false);
            return 0;
        }
        if (id >= IDC_CELL_BASE && id < IDC_CELL_BASE + 49) {
            int idx = id - IDC_CELL_BASE;
            HandleCellClick(hwnd, idx / 7, idx % 7);
            return 0;
        }
        return 0;
    }

    case WM_DESTROY:
        DeleteObject(g_brBg);
        DeleteObject(g_brPanel);
        DeleteObject(g_brCell);
        DeleteObject(g_fontTitle);
        DeleteObject(g_fontUI);
        DeleteObject(g_fontCell);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIBoardGamesGUI";
    wc.hbrBackground = CreateSolidBrush(COL_BG);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FCAIBoardGamesGUI", "FCAI Board Games Suite",
                              WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT, 480, 520,
                              nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
