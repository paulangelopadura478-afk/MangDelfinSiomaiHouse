#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <objbase.h>
#include <gdiplus.h>
#include <winhttp.h>
#include <shellapi.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <sstream>
#include <cstdio>
#include <cwchar>
#include <algorithm>
#include <iomanip>

#include "supabase_config.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "ole32.lib")

using Gdiplus::Bitmap;
using Gdiplus::Graphics;

constexpr int IDC_MENU_LIST     = 100;
constexpr int IDC_QTY_EDIT      = 101;
constexpr int IDC_ADD_BTN       = 102;
constexpr int IDC_ORDER_LIST    = 103;
constexpr int IDC_REMOVE_BTN    = 104;
constexpr int IDC_CLEAR_BTN     = 105;
constexpr int IDC_TOTAL_LABEL   = 106;
constexpr int IDC_PAYMENT_EDIT  = 107;
constexpr int IDC_CHECKOUT_BTN  = 108;
constexpr int IDC_CHANGE_LABEL  = 109;
constexpr int IDC_HISTORY_BTN   = 110;
constexpr int IDC_STATUS_LABEL  = 111;
constexpr int IDC_QTY_LABEL     = 112;
constexpr int IDC_PAYMENT_LABEL = 113;
constexpr int IDC_QTY_MINUS     = 114;
constexpr int IDC_QTY_PLUS      = 115;
constexpr int IDC_PAY_CASH      = 116;
constexpr int IDC_PAY_GCASH     = 117;
constexpr int IDC_INVENTORY_BTN = 118;
constexpr int IDC_GET_RECEIPT_BTN = 119;
constexpr int IDC_RECEIPT_DONE    = 120;
constexpr int IDC_RECEIPT_VIEW    = 121;
constexpr int IDC_RECEIPT_DOWNLOAD= 122;
constexpr int IDC_DISCOUNT_COMBO  = 123;
constexpr int IDC_CUSTOM_DISCOUNT = 124;
constexpr int IDC_DISCOUNT_LABEL  = 125;
constexpr int IDC_WAITING_BTN     = 126;
constexpr int IDC_FULLSCREEN_BTN  = 127;
constexpr int IDC_ORDER_DINEIN    = 128;
constexpr int IDC_ORDER_TAKEOUT   = 129;
constexpr int IDC_ADDONS_BTN      = 130;
constexpr int IDC_CASH_EXACT      = 131;
constexpr int IDC_CASH_50         = 132;
constexpr int IDC_CASH_100        = 133;
constexpr int IDC_CASH_200        = 134;
constexpr int IDC_CASH_500        = 135;
constexpr int IDC_CASH_1000       = 136;
constexpr int IDC_EDIT_ORDER_BTN  = 137;

constexpr int IDC_ADDON_TOYO         = 310;
constexpr int IDC_ADDON_FRIED_GARLIC = 311;
constexpr int IDC_ADDON_CHILI_GARLIC = 312;
constexpr int IDC_ADDON_EXTRA_RICE   = 313;
constexpr int IDC_ADDON_TOTAL_LABEL  = 314;

constexpr int IDC_SODA_COKE   = 320;
constexpr int IDC_SODA_SPRITE = 321;
constexpr int IDC_SODA_ROYAL  = 322;
constexpr int IDC_SODA_LEMON  = 323;
constexpr int IDC_SODA_RC     = 324;

constexpr int IDC_WAIT_LIST       = 500;
constexpr int IDC_WAIT_READY_BTN  = 501;
constexpr int IDC_WAIT_SERVED_BTN = 502;
constexpr int IDC_WAIT_REFRESH_BTN= 503;
constexpr int IDC_WAIT_NOW_LABEL  = 504;
constexpr int IDC_WAIT_CLEAR_BTN  = 505;
constexpr int IDC_WAIT_PREP_BTN   = 506;
constexpr int IDC_HISTORY_EDIT  = 200;
constexpr int IDC_HISTORY_DATE  = 201;

constexpr int IDC_INV_TAB           = 400;
constexpr int IDC_STOCK_LIST        = 401;
constexpr int IDC_STOCK_QTY_EDIT    = 402;
constexpr int IDC_STOCK_RESTOCK_BTN = 403;
constexpr int IDC_ORDER_NAME_EDIT   = 404;
constexpr int IDC_ORDER_QTY_EDIT    = 405;
constexpr int IDC_ORDER_NOTE_EDIT   = 406;
constexpr int IDC_ORDER_PLACE_BTN   = 407;
constexpr int IDC_ORDER_LIST_HIST   = 408;
constexpr int IDC_ORDER_MENU_COMBO  = 409;
constexpr int IDC_STOCK_SET_BTN     = 410;
constexpr int IDC_STOCK_RESET_BTN   = 411;
constexpr int IDC_DB_RESET_BTN      = 412;

constexpr int IDC_POP_MINUS = 300;
constexpr int IDC_POP_PLUS  = 301;
constexpr int IDC_POP_QTY   = 302;
constexpr int IDC_POP_ADD   = 303;
constexpr int IDC_POP_CANCEL= 304;

constexpr int IDR_LOGO_PNG = 101;

struct MenuItem {
    int code;
    std::wstring name;
    double price;
};

struct AddonSelection {
    bool toyo = false;
    bool friedGarlic = false;
    bool chiliGarlic = false;
    bool extraRice = false;
    std::wstring sodaFlavor;
};

struct OrderLine {
    int code;
    std::wstring name;
    double unitPrice;
    int quantity;
    AddonSelection addons{};
    double lineTotal() const { return unitPrice * quantity; }
};

struct Transaction {
    int number;
    int waitingNumber;
    std::wstring receiptCode;
    std::wstring timestamp;
    std::vector<OrderLine> items;
    double subtotal;
    std::wstring discountName;
    double discountPercent;
    double discountAmount;
    double totalAmount;
    double amountPaid;
    double change;
    std::wstring paymentMethod;
    std::wstring orderType;
};

struct StockItem {
    int code;
    std::wstring name;
    double qty;
};

struct StockOrder {
    int number;
    std::wstring timestamp;
    std::wstring itemName;
    int qty;
    std::wstring note;
};

struct Recipe {
    int menuCode;
    std::vector<std::wstring> ingredients;
};

static std::vector<MenuItem> g_menu = {
    {1,  L"Pork Siomai (per piece)",         10.00},
    {2,  L"Chicken Siomai (per piece)",      10.00},
    {3,  L"Beef Siomai (per piece)",         12.00},
    {4,  L"Jumbo Siomai (per piece)",        15.00},
    {5,  L"Siomai Rice Meal (5 pcs + rice)", 50.00},
    {6,  L"Bottled Water",                   15.00},
    {7,  L"Softdrinks (in can)",             35.00},
    {8,  L"Gulaman Drink (Small)",            5.00},
    {9,  L"Gulaman Drink (Large)",           10.00},
};

static std::vector<OrderLine>   g_cart;
static std::vector<Transaction> g_history;
static int g_nextTxnNo = 1;
static int g_nextWaitingNumber = 1;
static const wchar_t* LOG_FILE = L"transactions_log.txt";

struct WaitingEntry {
    int waitingNumber;
    std::wstring itemsSummary;
    std::wstring status;
    std::wstring createdAt;
};

static std::vector<WaitingEntry> g_waitingQueue;

static std::wstring BuildItemsSummary(const std::vector<OrderLine>& items) {
    std::wstring summary;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) summary += L", ";
        summary += std::to_wstring(items[i].quantity) + L"x " + items[i].name;
    }
    return summary;
}

static void InitNumbersFromLog() {
    FILE* f = _wfopen(LOG_FILE, L"r, ccs=UTF-8");
    if (!f) return;
    wchar_t line[256];
    int maxWait = 0;
    int maxTxn = 0;
    while (fgetws(line, 256, f)) {
        int w = 0, t = 0;
        if (swscanf_s(line, L"Waiting No    : %d", &w) == 1) {
            if (w > maxWait) maxWait = w;
        } else if (swscanf_s(line, L"Transaction No: %d", &t) == 1) {
            if (t > maxTxn) maxTxn = t;
        }
    }
    fclose(f);
    if (maxWait >= g_nextWaitingNumber) g_nextWaitingNumber = maxWait + 1;
    if (maxTxn >= g_nextTxnNo) g_nextTxnNo = maxTxn + 1;
}

static const std::vector<Recipe> g_recipes = {
    {1, {L"Ground Pork (kg)", L"Minced Shrimp (kg) or Pork Fat (kg)", L"Garlic (kg)", L"Onions (kg)", L"Scallions (bundle)", L"Soy Sauce (bottle)", L"Sesame Oil (bottle)", L"Cornstarch (kg)", L"Salt (kg)", L"Pepper (kg)", L"Wanton Wrappers - Regular (pack)"}},
    {2, {L"Ground Chicken (kg)", L"Garlic (kg)", L"Onions (kg)", L"Carrots (kg) or Water Chestnuts (can)", L"Soy Sauce (bottle)", L"Sesame Oil (bottle)", L"Cornstarch (kg)", L"All-Purpose Seasoning (pack)", L"Wanton Wrappers - Regular (pack)"}},
    {3, {L"Ground Beef (kg)", L"Garlic (kg)", L"Onions (kg)", L"Soy Sauce (bottle)", L"Sesame Oil (bottle)", L"Cornstarch (kg)", L"Salt (kg)", L"Pepper (kg)", L"Wanton Wrappers - Regular (pack)"}},
    {4, {L"Ground Pork (kg), Ground Beef (kg), or Minced Shrimp (kg)", L"Garlic (kg)", L"Onions (kg)", L"Water Chestnuts (can)", L"Soy Sauce (bottle)", L"Sesame Oil (bottle)", L"Wanton Wrappers - Jumbo/Thick (pack)"}},
    {5, {L"Pork Siomai ingredients", L"White Rice (kg)"}},
    {6, {L"Bottled Water - Purified/Mineral (case)"}},
    {7, {L"Softdrinks in Can (case)"}},
    {8, {L"Sago / Gulaman Flakes (pack)", L"Brown Sugar / Arnibal (kg)", L"Water", L"Vanilla Extract (bottle) or Pandan Leaves (bundle)"}},
    {9, {L"Sago / Gulaman Flakes (pack)", L"Brown Sugar / Arnibal (kg)", L"Water", L"Vanilla Extract (bottle) or Pandan Leaves (bundle)"}},
};

static std::vector<StockItem>   g_stock;
static std::vector<StockOrder>  g_stockOrders;
static int g_nextStockOrderNo = 1;
static const wchar_t* STOCK_ORDER_LOG_FILE = L"stock_orders_log.txt";
static const int LOW_STOCK_THRESHOLD = 10;

static StockItem* FindStock(int code);

static const wchar_t* STOCK_FILE = L"stock_data.txt";

static void SaveStockToFile() {
    FILE* f = _wfopen(STOCK_FILE, L"w, ccs=UTF-8");
    if (!f) return;
    for (const auto& s : g_stock) {
        fwprintf(f, L"%d\t%.2f\r\n", s.code, s.qty);
    }
    fclose(f);
}

static bool LoadStockFromFile() {
    FILE* f = _wfopen(STOCK_FILE, L"r, ccs=UTF-8");
    if (!f) return false;
    int code = 0;
    double qty = 0.0;
    while (fwscanf_s(f, L"%d\t%lf", &code, &qty) == 2) {
        StockItem* item = FindStock(code);
        if (item) {
            item->qty = qty;
        }
    }
    fclose(f);
    return true;
}

static void InitStock() {
    g_stock.clear();
    for (const auto& m : g_menu) {
        if (m.code == 9) continue;
        if (m.code == 8) g_stock.push_back({ m.code, L"Gulaman Drink (gallons)", 5.0 });
        else g_stock.push_back({ m.code, m.name, 50.0 });
    }
    if (!LoadStockFromFile()) {
        SaveStockToFile();
    }
}

static StockItem* FindStock(int code) {
    if (code == 9) code = 8;
    for (auto& s : g_stock) if (s.code == code) return &s;
    return nullptr;
}

static double StockUsage(int menuCode, int quantity) {
    if (menuCode == 8) return quantity / 16.0;
    if (menuCode == 9) return quantity / 8.0;
    return (double)quantity;
}

static bool IsGulamanStock(const StockItem& stock) {
    return stock.code == 8;
}

static std::wstring StockQuantityText(const StockItem& stock) {
    if (IsGulamanStock(stock)) {
        wchar_t text[32];
        swprintf(text, 32, L"%.2f gal", stock.qty);
        return text;
    }
    return std::to_wstring((int)stock.qty);
}

static const Recipe* FindRecipe(int menuCode) {
    for (const auto& recipe : g_recipes) {
        if (recipe.menuCode == menuCode) return &recipe;
    }
    return nullptr;
}

static void PopulateIngredientCombo(HWND ingredientCombo, int menuCode) {
    SendMessageW(ingredientCombo, CB_RESETCONTENT, 0, 0);
    const Recipe* recipe = FindRecipe(menuCode);
    if (!recipe) return;
    for (const auto& ingredient : recipe->ingredients) {
        SendMessageW(ingredientCombo, CB_ADDSTRING, 0, (LPARAM)ingredient.c_str());
    }
    SendMessageW(ingredientCombo, CB_SETCURSEL, 0, 0);
}

static void DeductStockForCart(const std::vector<OrderLine>& cart) {
    for (const auto& line : cart) {
        StockItem* s = FindStock(line.code);
        if (s) {
            s->qty -= StockUsage(line.code, line.quantity);
            if (s->qty < 0) s->qty = 0;
        }
    }
    SaveStockToFile();
}

static bool HasEnoughStockForCart(const std::vector<OrderLine>& cart, std::wstring& shortage) {
    for (const auto& stock : g_stock) {
        double required = 0;
        for (const auto& line : cart) {
            StockItem* lineStock = FindStock(line.code);
            if (lineStock == &stock) required += StockUsage(line.code, line.quantity);
        }
        if (stock.qty < required) {
            shortage = stock.name + L" has only " + StockQuantityText(stock) + L" left in stock.";
            return false;
        }
    }
    return true;
}

static HWND g_hMenuList = nullptr;
static HWND g_hQtyEdit = nullptr;
static HWND g_hOrderList = nullptr;
static HWND g_hTotalLabel = nullptr;
static HWND g_hPaymentEdit = nullptr;
static HWND g_hChangeLabel = nullptr;
static HWND g_hStatusLabel = nullptr;
static HWND g_hDiscountCombo = nullptr;
static HWND g_hCustomDiscountEdit = nullptr;
static HWND g_hDiscountLabel = nullptr;

static HWND g_hInventoryBtn = nullptr;
static HWND g_hReceiptBtn = nullptr;
static HWND g_hWaitingBtn = nullptr;
static HWND g_hFullscreenBtn = nullptr;

static HWND g_hMenuHeader = nullptr;
static HWND g_hQtyLabel = nullptr;
static HWND g_hQtyMinusBtn = nullptr;
static HWND g_hQtyPlusBtn = nullptr;
static HWND g_hAddBtn = nullptr;
static HWND g_hHistoryBtn = nullptr;
static HWND g_hDiscountTypeLabel = nullptr;
static HWND g_hPercentLabel = nullptr;

static HWND g_hOrderHeader = nullptr;
static HWND g_hEditOrderBtn = nullptr;
static HWND g_hRemoveBtn = nullptr;
static HWND g_hClearBtn = nullptr;
static HWND g_hMethodLabel = nullptr;
static HWND g_hCashRadio = nullptr;
static HWND g_hGCashRadio = nullptr;
static HWND g_hPaymentLabel = nullptr;
static HWND g_hCheckoutBtn = nullptr;
static HWND g_hCashExactBtn = nullptr;
static HWND g_hCash50Btn = nullptr;
static HWND g_hCash100Btn = nullptr;
static HWND g_hCash200Btn = nullptr;
static HWND g_hCash500Btn = nullptr;
static HWND g_hCash1000Btn = nullptr;

static HWND g_hOrderTypeLabel = nullptr;
static HWND g_hDineInRadio = nullptr;
static HWND g_hTakeOutRadio = nullptr;

static bool g_isFullscreen = false;
static WINDOWPLACEMENT g_wpPrev = { sizeof(g_wpPrev) };
static HFONT g_hFontNormal, g_hFontBold, g_hFontTotal, g_hFontHuge, g_hFontServing;
static Bitmap* g_logoBitmap = nullptr;
static std::wstring g_latestReceiptQrPath;
static std::wstring g_latestReceiptCode;

static std::wstring Money(double amount) {
    wchar_t buf[64];
    swprintf(buf, 64, L"P%.2f", amount);
    return std::wstring(buf);
}

static std::wstring NowTimestamp() {
    SYSTEMTIME st; GetLocalTime(&st);
    const wchar_t* ampm = st.wHour < 12 ? L"AM" : L"PM";
    int h12 = st.wHour % 12; if (h12 == 0) h12 = 12;
    wchar_t buf[64];
    swprintf(buf, 64, L"%04d-%02d-%02d %02d:%02d:%02d %s",
             st.wYear, st.wMonth, st.wDay, h12, st.wMinute, st.wSecond, ampm);
    return std::wstring(buf);
}

static std::wstring DatePart(const std::wstring& timestamp) {
    return timestamp.substr(0, 10);
}

static const wchar_t* MONTH_NAMES[] = {
    L"January", L"February", L"March", L"April", L"May", L"June",
    L"July", L"August", L"September", L"October", L"November", L"December"
};

static std::wstring FormatLongDate(const std::wstring& ymd) {
    int y = 0, m = 0, d = 0;
    if (swscanf(ymd.c_str(), L"%d-%d-%d", &y, &m, &d) != 3 || m < 1 || m > 12) {
        return ymd;
    }
    wchar_t buf[64];
    swprintf(buf, 64, L"%s %d, %d", MONTH_NAMES[m - 1], d, y);
    return std::wstring(buf);
}

static std::wstring YmdFromSystemTime(const SYSTEMTIME& st) {
    wchar_t buf[16];
    swprintf(buf, 16, L"%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay);
    return std::wstring(buf);
}

static bool ParseYmdToSystemTime(const std::wstring& ymd, SYSTEMTIME& st) {
    int y = 0, m = 0, d = 0;
    if (swscanf(ymd.c_str(), L"%d-%d-%d", &y, &m, &d) != 3) return false;
    ZeroMemory(&st, sizeof(st));
    st.wYear = (WORD)y;
    st.wMonth = (WORD)m;
    st.wDay = (WORD)d;
    return true;
}

static void SetStatus(const std::wstring& text, bool isError) {
    SetWindowTextW(g_hStatusLabel, text.c_str());
    SetWindowLongPtr(g_hStatusLabel, GWLP_USERDATA, isError ? 1 : 0);
    InvalidateRect(g_hStatusLabel, nullptr, TRUE);
}

static double ParseMoneyInput(HWND hEdit, bool& ok) {
    wchar_t buf[64];
    GetWindowTextW(hEdit, buf, 64);
    std::wstring s(buf);
    size_t start = s.find_first_of(L"0123456789.");
    if (start == std::wstring::npos) { ok = false; return 0.0; }
    wchar_t* endPtr = nullptr;
    double val = wcstod(s.c_str() + start, &endPtr);
    ok = (endPtr != s.c_str() + start);
    return val;
}

static Bitmap* LoadLogoFromResource(HINSTANCE hInst) {
    HRSRC hRes = FindResourceW(hInst, MAKEINTRESOURCEW(IDR_LOGO_PNG), RT_RCDATA);
    if (!hRes) return nullptr;
    HGLOBAL hData = LoadResource(hInst, hRes);
    if (!hData) return nullptr;
    DWORD size = SizeofResource(hInst, hRes);
    void* pData = LockResource(hData);
    if (!pData || size == 0) return nullptr;

    HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!hBuffer) return nullptr;
    void* pBuffer = GlobalLock(hBuffer);
    memcpy(pBuffer, pData, size);
    GlobalUnlock(hBuffer);

    IStream* pStream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hBuffer, TRUE, &pStream)) || !pStream) {
        GlobalFree(hBuffer);
        return nullptr;
    }
    Bitmap* bmp = Bitmap::FromStream(pStream);
    pStream->Release();
    return bmp;
}

static void AddColumn(HWND lv, int index, const wchar_t* text, int width) {
    LVCOLUMNW col{};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    col.pszText = const_cast<wchar_t*>(text);
    col.cx = width;
    col.iSubItem = index;
    ListView_InsertColumn(lv, index, &col);
}

static void SetItemText(HWND lv, int row, int col, const std::wstring& text) {
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = col;
    item.pszText = const_cast<wchar_t*>(text.c_str());
    if (col == 0) ListView_InsertItem(lv, &item);
    else ListView_SetItem(lv, &item);
}

static void PopulateMenuList() {
    ListView_DeleteAllItems(g_hMenuList);
    for (size_t i = 0; i < g_menu.size(); i++) {
        const auto& m = g_menu[i];
        wchar_t codeBuf[16]; swprintf(codeBuf, 16, L"%d", m.code);
        SetItemText(g_hMenuList, (int)i, 0, codeBuf);
        SetItemText(g_hMenuList, (int)i, 1, m.name);
        SetItemText(g_hMenuList, (int)i, 2, Money(m.price));
        const StockItem* stock = FindStock(m.code);
        double available = stock ? stock->qty : 0;
        std::wstring stockText = available <= 0 ? L"OUT" : StockQuantityText(*stock);
        SetItemText(g_hMenuList, (int)i, 3, stockText);
    }
}

static double CurrentSubtotal();
static void UpdatePricingDisplay();

static void RefreshOrderList() {
    ListView_DeleteAllItems(g_hOrderList);
    double subtotal = 0.0;
    for (size_t i = 0; i < g_cart.size(); i++) {
        const auto& line = g_cart[i];
        SetItemText(g_hOrderList, (int)i, 0, line.name);
        wchar_t qtyBuf[16]; swprintf(qtyBuf, 16, L"%d", line.quantity);
        SetItemText(g_hOrderList, (int)i, 1, qtyBuf);
        SetItemText(g_hOrderList, (int)i, 2, Money(line.unitPrice));
        SetItemText(g_hOrderList, (int)i, 3, Money(line.lineTotal()));
        subtotal += line.lineTotal();
    }
    UpdatePricingDisplay();
    SetWindowTextW(g_hChangeLabel, L"Change: P0.00");
}

static double CurrentSubtotal() {
    double subtotal = 0.0;
    for (auto& l : g_cart) subtotal += l.lineTotal();
    return subtotal;
}

static std::string WideToUtf8(const std::wstring& value) {
    if (value.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), (int)value.size(), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.c_str(), (int)value.size(), result.data(), size, nullptr, nullptr);
    return result;
}

static std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), result.data(), size);
    return result;
}

static std::string JsonEscape(const std::string& value) {
    std::string result;
    for (unsigned char ch : value) {
        switch (ch) {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\b': result += "\\b"; break;
            case '\f': result += "\\f"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default:
                if (ch < 0x20) {
                    char buffer[7];
                    sprintf_s(buffer, "\\u%04x", ch);
                    result += buffer;
                } else {
                    result += ch;
                }
        }
    }
    return result;
}

static bool SupabaseRequest(const wchar_t* method, const std::wstring& path,
                            const std::string& body, std::string& response,
                            const std::wstring& extraHeaders = L"") {
    HINTERNET session = WinHttpOpen(L"MangDelfinPOS/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                    WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) return false;
    HINTERNET connect = WinHttpConnect(session, SUPABASE_HOST, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!connect) {
        WinHttpCloseHandle(session);
        return false;
    }
    HINTERNET request = WinHttpOpenRequest(connect, method, path.c_str(), nullptr,
                                           WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                           WINHTTP_FLAG_SECURE);
    if (!request) {
        WinHttpCloseHandle(connect);
        WinHttpCloseHandle(session);
        return false;
    }
    std::wstring headers = L"apikey: " + std::wstring(SUPABASE_ANON_KEY) +
        L"\r\nAuthorization: Bearer " + std::wstring(SUPABASE_ANON_KEY) +
        L"\r\nContent-Type: application/json\r\n" + extraHeaders;
    BOOL sent = WinHttpSendRequest(request, headers.c_str(), (DWORD)-1L,
                                   body.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body.data(),
                                   (DWORD)body.size(), (DWORD)body.size(), 0);
    if (sent) sent = WinHttpReceiveResponse(request, nullptr);
    DWORD status = 0;
    DWORD statusSize = sizeof(status);
    if (sent) WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                  WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize,
                                  WINHTTP_NO_HEADER_INDEX);
    if (sent) {
        for (;;) {
            DWORD available = 0;
            if (!WinHttpQueryDataAvailable(request, &available) || available == 0) break;
            std::string chunk(available, '\0');
            DWORD read = 0;
            if (!WinHttpReadData(request, chunk.data(), available, &read)) break;
            response.append(chunk.data(), read);
        }
    }
    WinHttpCloseHandle(request);
    WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return sent && status >= 200 && status < 300;
}

static std::wstring JsonField(const std::string& json, const char* field) {
    std::string key = "\"" + std::string(field) + "\"";
    size_t start = json.find(key);
    if (start == std::string::npos) return L"";
    start = json.find(':', start + key.size());
    if (start == std::string::npos) return L"";
    start = json.find_first_not_of(" \t\r\n", start + 1);
    if (start == std::string::npos) return L"";
    if (json[start] == '"') {
        size_t end = json.find('"', start + 1);
        return end == std::string::npos ? L"" : Utf8ToWide(json.substr(start + 1, end - start - 1));
    }
    size_t end = json.find_first_of(",}]", start);
    return Utf8ToWide(json.substr(start, end == std::string::npos ? std::string::npos : end - start));
}

static std::wstring CreateReceiptCode() {
    GUID guid{};
    if (FAILED(CoCreateGuid(&guid))) return L"MDSH-" + std::to_wstring(GetTickCount64());
    wchar_t guidText[64];
    StringFromGUID2(guid, guidText, 64);
    std::wstring result = L"MDSH-";
    for (wchar_t ch : std::wstring(guidText)) {
        if (ch != L'{' && ch != L'}') result += ch;
    }
    return result;
}

static bool GenerateReceiptQr(const std::wstring& receiptCode) {
    try {
        cv::Ptr<cv::QRCodeEncoder> encoder = cv::QRCodeEncoder::create();
        cv::Mat image;
        std::wstring receiptUrl = L"https://" + std::wstring(SUPABASE_HOST) +
            L"/functions/v1/receipt?code=" + receiptCode;
        encoder->encode(WideToUtf8(receiptUrl), image);
        return cv::imwrite("receipt_qr_" + WideToUtf8(receiptCode) + ".png", image);
    } catch (const cv::Exception&) {
        return false;
    }
}

static std::wstring SelectedDiscountName() {
    if (!g_hDiscountCombo) return L"No discount";
    int selection = (int)SendMessageW(g_hDiscountCombo, CB_GETCURSEL, 0, 0);
    if (selection == CB_ERR) return L"No discount";
    wchar_t text[64];
    SendMessageW(g_hDiscountCombo, CB_GETLBTEXT, selection, (LPARAM)text);
    return text;
}

static double SelectedDiscountPercent() {
    if (!g_hDiscountCombo) return 0.0;
    int selection = (int)SendMessageW(g_hDiscountCombo, CB_GETCURSEL, 0, 0);
    if (selection == CB_ERR) return 0.0;
    if (selection != 4) return (double)SendMessageW(g_hDiscountCombo, CB_GETITEMDATA, selection, 0);
    wchar_t text[32];
    GetWindowTextW(g_hCustomDiscountEdit, text, 32);
    wchar_t* end = nullptr;
    double percent = wcstod(text, &end);
    if (end == text || *end != L'\0') return 0.0;
    return std::clamp(percent, 0.0, 100.0);
}

static void UpdateDiscountInputState() {
    int selection = g_hDiscountCombo ? (int)SendMessageW(g_hDiscountCombo, CB_GETCURSEL, 0, 0) : 0;
    if (g_hCustomDiscountEdit) EnableWindow(g_hCustomDiscountEdit, selection == 4);
}

static double CurrentNetTotal() {
    double subtotal = CurrentSubtotal();
    double percent = SelectedDiscountPercent();
    double discount = subtotal * percent / 100.0;
    return std::max(0.0, subtotal - discount);
}

static void UpdateLiveChangeDisplay() {
    if (!g_hChangeLabel || !g_hPaymentEdit) return;
    double total = CurrentNetTotal();
    bool ok = false;
    double paid = ParseMoneyInput(g_hPaymentEdit, ok);
    if (!ok || paid <= 0.0) {
        SetWindowTextW(g_hChangeLabel, L"Change: P0.00");
    } else if (paid >= total) {
        SetWindowTextW(g_hChangeLabel, (L"Change: " + Money(paid - total)).c_str());
    } else {
        SetWindowTextW(g_hChangeLabel, (L"Short by: " + Money(total - paid)).c_str());
    }
    InvalidateRect(g_hChangeLabel, nullptr, TRUE);
    UpdateWindow(g_hChangeLabel);
}

static void SetPaymentAmount(double amount) {
    if (!g_hPaymentEdit) return;
    if (amount <= 0.0) {
        SetWindowTextW(g_hPaymentEdit, L"");
        UpdateLiveChangeDisplay();
        return;
    }
    std::wstringstream ss;
    ss << std::fixed << std::setprecision(2) << amount;
    SetWindowTextW(g_hPaymentEdit, ss.str().c_str());
    UpdateLiveChangeDisplay();
}

static void UpdatePricingDisplay() {
    double subtotal = CurrentSubtotal();
    double percent = SelectedDiscountPercent();
    double discount = subtotal * percent / 100.0;
    if (g_hDiscountLabel) {
        std::wstring label = percent > 0.0 ? L"Discount (" + SelectedDiscountName() + L"): -" + Money(discount) : L"Discount: P0.00";
        SetWindowTextW(g_hDiscountLabel, label.c_str());
        InvalidateRect(g_hDiscountLabel, nullptr, TRUE);
    }
    if (g_hTotalLabel) {
        SetWindowTextW(g_hTotalLabel, (L"Total: " + Money(subtotal - discount)).c_str());
        InvalidateRect(g_hTotalLabel, nullptr, TRUE);
    }
    UpdateLiveChangeDisplay();
}

static std::wstring ReceiptPdfUrl(bool download) {
    if (g_latestReceiptCode.empty()) return L"";
    std::wstring url = L"https://" + std::wstring(SUPABASE_HOST) +
        L"/functions/v1/receipt?code=" + g_latestReceiptCode;
    if (download) url += L"&download=1";
    return url;
}

static void OpenReceiptPdf(bool download) {
    std::wstring url = ReceiptPdfUrl(download);
    if (!url.empty()) ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

static bool StoreReceiptInSupabase(const Transaction& txn) {
    std::ostringstream items;
    items << "[";
    for (size_t i = 0; i < txn.items.size(); ++i) {
        const auto& line = txn.items[i];
        if (i) items << ',';
        items << "{\"name\":\"" << JsonEscape(WideToUtf8(line.name)) << "\",\"quantity\":"
              << line.quantity << ",\"unit_price\":" << std::fixed << std::setprecision(2)
              << line.unitPrice << "}";
    }
    items << "]";
    std::ostringstream json;
    json << "{\"receipt_code\":\"" << JsonEscape(WideToUtf8(txn.receiptCode))
         << "\",\"transaction_number\":" << txn.number
         << ",\"waiting_number\":" << txn.waitingNumber
         << ",\"transaction_time\":\"" << JsonEscape(WideToUtf8(txn.timestamp))
         << "\",\"payment_method\":\"" << JsonEscape(WideToUtf8(txn.paymentMethod))
         << "\",\"subtotal\":" << std::fixed << std::setprecision(2) << txn.subtotal
         << ",\"discount_name\":\"" << JsonEscape(WideToUtf8(txn.discountName))
         << "\",\"discount_percent\":" << txn.discountPercent
         << ",\"discount_amount\":" << txn.discountAmount
         << ",\"total_amount\":" << txn.totalAmount
         << ",\"amount_paid\":" << txn.amountPaid
         << ",\"change_amount\":" << txn.change
         << ",\"items\":" << items.str() << "}";
    std::string response;
    bool ok = SupabaseRequest(L"POST", L"/rest/v1/receipts", json.str(), response);
    if (!ok) {
        std::ostringstream fb;
        fb << "{\"receipt_code\":\"" << JsonEscape(WideToUtf8(txn.receiptCode))
           << "\",\"transaction_number\":" << txn.number
           << ",\"transaction_time\":\"" << JsonEscape(WideToUtf8(txn.timestamp))
           << "\",\"payment_method\":\"" << JsonEscape(WideToUtf8(txn.paymentMethod))
           << "\",\"subtotal\":" << std::fixed << std::setprecision(2) << txn.subtotal
           << ",\"amount_paid\":" << txn.amountPaid
           << ",\"change_amount\":" << txn.change
           << ",\"items\":" << items.str() << "}";
        std::string fbResponse;
        ok = SupabaseRequest(L"POST", L"/rest/v1/receipts", fb.str(), fbResponse);
    }
    return ok;
}

static bool SyncMenuStatusToSupabase() {
    std::ostringstream menuArr;
    menuArr << "[";
    for (size_t i = 0; i < g_menu.size(); ++i) {
        const auto& item = g_menu[i];
        const StockItem* stock = FindStock(item.code);
        bool available = stock && stock->qty >= StockUsage(item.code, 1);
        if (i) menuArr << ',';
        menuArr << "{\"menu_code\":" << item.code
                << ",\"item_name\":\"" << JsonEscape(WideToUtf8(item.name)) << "\""
                << ",\"available\":" << (available ? "true" : "false")
                << ",\"stock_text\":\"" << JsonEscape(stock ? WideToUtf8(StockQuantityText(*stock)) : "0") << "\"}";
    }
    menuArr << "]";
    std::string response;
    bool ok = SupabaseRequest(L"POST", L"/rest/v1/menu_status", menuArr.str(), response,
        L"Prefer: resolution=merge-duplicates\r\n");
    if (!ok) {
        std::ostringstream fnMenu;
        fnMenu << "{\"menu\":[";
        for (size_t i = 0; i < g_menu.size(); ++i) {
            const auto& item = g_menu[i];
            const StockItem* stock = FindStock(item.code);
            bool available = stock && stock->qty >= StockUsage(item.code, 1);
            if (i) fnMenu << ',';
            fnMenu << "{\"code\":" << item.code
                   << ",\"name\":\"" << JsonEscape(WideToUtf8(item.name)) << "\""
                   << ",\"available\":" << (available ? "true" : "false")
                   << ",\"stock_text\":\"" << JsonEscape(stock ? WideToUtf8(StockQuantityText(*stock)) : "0") << "\"}";
        }
        fnMenu << "]}";
        SupabaseRequest(L"POST", L"/functions/v1/menu-status", fnMenu.str(), response,
            L"x-pos-sync-key: " + std::wstring(POS_SYNC_KEY) + L"\r\n");
    }
    return ok;
}

static bool SyncNewWaitingEntry(int waitingNumber, const std::wstring& itemsSummary) {
    std::ostringstream json;
    json << "{\"waiting_number\":" << waitingNumber
         << ",\"items_summary\":\"" << JsonEscape(WideToUtf8(itemsSummary)) << "\""
         << ",\"status\":\"preparing\"}";
    std::string response;
    bool ok = SupabaseRequest(L"POST", L"/rest/v1/waiting_queue?on_conflict=waiting_number", json.str(), response,
        L"Prefer: resolution=merge-duplicates\r\n");
    if (!ok) {
        SupabaseRequest(L"POST", L"/functions/v1/waiting-queue", json.str(), response,
            L"x-pos-sync-key: " + std::wstring(POS_SYNC_KEY) + L"\r\n");
    }
    return ok;
}

static bool UpdateWaitingStatus(int waitingNumber, const std::string& newStatus) {
    std::ostringstream json;
    json << "{\"status\":\"" << newStatus << "\"}";
    std::string response;
    std::wstring path = L"/rest/v1/waiting_queue?waiting_number=eq." + std::to_wstring(waitingNumber);
    bool ok = SupabaseRequest(L"PATCH", path, json.str(), response);
    if (!ok) {
        std::ostringstream fnJson;
        fnJson << "{\"waiting_number\":" << waitingNumber << ",\"status\":\"" << newStatus << "\"}";
        SupabaseRequest(L"PATCH", L"/functions/v1/waiting-queue", fnJson.str(), response,
            L"x-pos-sync-key: " + std::wstring(POS_SYNC_KEY) + L"\r\n");
    }
    return ok;
}

static LRESULT CALLBACK ReceiptQrWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND:
            if (LOWORD(wParam) == IDC_RECEIPT_DONE) DestroyWindow(hwnd);
            else if (LOWORD(wParam) == IDC_RECEIPT_VIEW) OpenReceiptPdf(false);
            else if (LOWORD(wParam) == IDC_RECEIPT_DOWNLOAD) OpenReceiptPdf(true);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            Graphics graphics(hdc);
            graphics.Clear(Gdiplus::Color(255, 255, 255, 255));
            Bitmap qr(g_latestReceiptQrPath.c_str());
            if (qr.GetLastStatus() == Gdiplus::Ok) {
                graphics.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);
                graphics.DrawImage(&qr, 80, 90, 300, 300);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void ShowReceiptQrWindow(HWND parent) {
    if (g_latestReceiptQrPath.empty()) {
        MessageBoxW(parent, L"Complete a sale first to create a receipt QR code.", L"Get Receipt", MB_OK | MB_ICONINFORMATION);
        return;
    }
    static bool registered = false;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(parent, GWLP_HINSTANCE);
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = ReceiptQrWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"MangDelfinReceiptQrWnd";
        RegisterClassExW(&wc);
        registered = true;
    }
    HWND receipt = CreateWindowExW(WS_EX_DLGMODALFRAME, L"MangDelfinReceiptQrWnd", L"Get Receipt",
        WS_CAPTION | WS_SYSMENU | WS_POPUP, CW_USEDEFAULT, CW_USEDEFAULT, 460, 550,
        parent, nullptr, hInst, nullptr);
    HWND title = CreateWindowExW(0, L"STATIC", L"Scan to get your receipt", WS_CHILD | WS_VISIBLE | SS_CENTER,
        40, 25, 380, 26, receipt, nullptr, hInst, nullptr);
    SendMessageW(title, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);
    HWND hint = CreateWindowExW(0, L"STATIC", L"Scan with a phone, or open/download the receipt below.",
        WS_CHILD | WS_VISIBLE | SS_CENTER, 25, 55, 410, 22, receipt, nullptr, hInst, nullptr);
    SendMessageW(hint, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    HWND view = CreateWindowExW(0, L"BUTTON", L"View Purchased Items (PDF)", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        80, 410, 300, 32, receipt, (HMENU)(INT_PTR)IDC_RECEIPT_VIEW, hInst, nullptr);
    SendMessageW(view, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);
    HWND download = CreateWindowExW(0, L"BUTTON", L"Download Receipt PDF", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        80, 450, 300, 32, receipt, (HMENU)(INT_PTR)IDC_RECEIPT_DOWNLOAD, hInst, nullptr);
    SendMessageW(download, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);
    HWND done = CreateWindowExW(0, L"BUTTON", L"Done", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        80, 492, 300, 32, receipt, (HMENU)(INT_PTR)IDC_RECEIPT_DONE, hInst, nullptr);
    SendMessageW(done, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);
    ShowWindow(receipt, SW_SHOW);
    UpdateWindow(receipt);
}

static void UpdateNowServingLabel(HWND hwnd) {
    HWND lbl = GetDlgItem(hwnd, IDC_WAIT_NOW_LABEL);
    if (!lbl) return;
    std::wstring text = L"NOW SERVING: None";
    std::vector<int> readyNumbers;
    for (const auto& e : g_waitingQueue) {
        if (e.status == L"ready") {
            readyNumbers.push_back(e.waitingNumber);
        }
    }
    if (!readyNumbers.empty()) {
        text = L"NOW SERVING: ";
        for (size_t i = 0; i < readyNumbers.size(); ++i) {
            if (i > 0) text += L", ";
            text += L"#" + std::to_wstring(readyNumbers[i]);
        }
    }
    SetWindowTextW(lbl, text.c_str());
    InvalidateRect(lbl, nullptr, TRUE);
    UpdateWindow(lbl);
}

static void RefreshWaitingList(HWND hwnd) {
    HWND list = GetDlgItem(hwnd, IDC_WAIT_LIST);
    if (!list) return;
    ListView_DeleteAllItems(list);
    for (size_t i = 0; i < g_waitingQueue.size(); i++) {
        const auto& item = g_waitingQueue[i];
        SetItemText(list, (int)i, 0, L"#" + std::to_wstring(item.waitingNumber));
        SetItemText(list, (int)i, 1, item.itemsSummary);
        std::wstring displayStatus = item.status;
        if (item.status == L"ready") displayStatus = L"READY FOR PICKUP";
        else if (item.status == L"preparing") displayStatus = L"PREPARING";
        else if (item.status == L"served") displayStatus = L"SERVED";
        SetItemText(list, (int)i, 2, displayStatus);
        SetItemText(list, (int)i, 3, item.createdAt);
    }
    UpdateNowServingLabel(hwnd);
}

static LRESULT CALLBACK WaitingQueueWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            HWND hList = GetDlgItem(hwnd, IDC_WAIT_LIST);
            if (id == IDC_WAIT_PREP_BTN) {
                int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
                if (sel >= 0 && sel < (int)g_waitingQueue.size()) {
                    g_waitingQueue[sel].status = L"preparing";
                    UpdateWaitingStatus(g_waitingQueue[sel].waitingNumber, "preparing");
                    RefreshWaitingList(hwnd);
                } else {
                    MessageBoxW(hwnd, L"Please select an order from the list first.", L"Waiting Queue", MB_OK | MB_ICONINFORMATION);
                }
            } else if (id == IDC_WAIT_READY_BTN) {
                int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
                if (sel >= 0 && sel < (int)g_waitingQueue.size()) {
                    g_waitingQueue[sel].status = L"ready";
                    UpdateWaitingStatus(g_waitingQueue[sel].waitingNumber, "ready");
                    RefreshWaitingList(hwnd);
                } else {
                    MessageBoxW(hwnd, L"Please select an order from the list first.", L"Waiting Queue", MB_OK | MB_ICONINFORMATION);
                }
            } else if (id == IDC_WAIT_SERVED_BTN) {
                int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
                if (sel >= 0 && sel < (int)g_waitingQueue.size()) {
                    g_waitingQueue[sel].status = L"served";
                    UpdateWaitingStatus(g_waitingQueue[sel].waitingNumber, "served");
                    RefreshWaitingList(hwnd);
                } else {
                    MessageBoxW(hwnd, L"Please select an order from the list first.", L"Waiting Queue", MB_OK | MB_ICONINFORMATION);
                }
            } else if (id == IDC_WAIT_CLEAR_BTN) {
                g_waitingQueue.erase(std::remove_if(g_waitingQueue.begin(), g_waitingQueue.end(),
                    [](const WaitingEntry& e) { return e.status == L"served"; }), g_waitingQueue.end());
                RefreshWaitingList(hwnd);
            } else if (id == IDC_WAIT_REFRESH_BTN) {
                RefreshWaitingList(hwnd);
            }
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            if ((HWND)lParam == GetDlgItem(hwnd, IDC_WAIT_NOW_LABEL)) {
                SetTextColor((HDC)wParam, RGB(0, 140, 60));
                SetBkColor((HDC)wParam, GetSysColor(COLOR_WINDOW));
                SetBkMode((HDC)wParam, OPAQUE);
                return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
            }
            break;
        }
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void ShowWaitingQueueWindow(HWND parent) {
    static bool registered = false;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(parent, GWLP_HINSTANCE);
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WaitingQueueWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"MangDelfinWaitingQueueWnd";
        RegisterClassExW(&wc);
        registered = true;
    }
    HWND wnd = CreateWindowExW(WS_EX_DLGMODALFRAME, L"MangDelfinWaitingQueueWnd",
        L"Waiting Queue Admin Panel",
        WS_CAPTION | WS_SYSMENU | WS_POPUP | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 650, 520,
        parent, nullptr, hInst, nullptr);

    HWND lblNow = CreateWindowExW(0, L"STATIC", L"NOW SERVING: None",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 15, 595, 36, wnd, (HMENU)(INT_PTR)IDC_WAIT_NOW_LABEL, hInst, nullptr);
    SendMessageW(lblNow, WM_SETFONT, (WPARAM)(g_hFontServing ? g_hFontServing : g_hFontHuge), TRUE);

    HWND list = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | WS_BORDER | WS_VSCROLL,
        20, 60, 595, 350, wnd, (HMENU)(INT_PTR)IDC_WAIT_LIST, hInst, nullptr);
    ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    SendMessageW(list, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    AddColumn(list, 0, L"Order #", 70);
    AddColumn(list, 1, L"Items", 240);
    AddColumn(list, 2, L"Status", 130);
    AddColumn(list, 3, L"Ordered At", 140);

    HWND btnPrep = CreateWindowExW(0, L"BUTTON", L"Mark Preparing",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        15, 425, 115, 34, wnd, (HMENU)(INT_PTR)IDC_WAIT_PREP_BTN, hInst, nullptr);
    SendMessageW(btnPrep, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);

    HWND btnReady = CreateWindowExW(0, L"BUTTON", L"Mark Ready",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        135, 425, 115, 34, wnd, (HMENU)(INT_PTR)IDC_WAIT_READY_BTN, hInst, nullptr);
    SendMessageW(btnReady, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);

    HWND btnServed = CreateWindowExW(0, L"BUTTON", L"Mark Served",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        255, 425, 115, 34, wnd, (HMENU)(INT_PTR)IDC_WAIT_SERVED_BTN, hInst, nullptr);
    SendMessageW(btnServed, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);

    HWND btnClear = CreateWindowExW(0, L"BUTTON", L"Clear Served",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        375, 425, 115, 34, wnd, (HMENU)(INT_PTR)IDC_WAIT_CLEAR_BTN, hInst, nullptr);
    SendMessageW(btnClear, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);

    HWND btnRefresh = CreateWindowExW(0, L"BUTTON", L"Refresh",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        495, 425, 115, 34, wnd, (HMENU)(INT_PTR)IDC_WAIT_REFRESH_BTN, hInst, nullptr);
    SendMessageW(btnRefresh, WM_SETFONT, (WPARAM)g_hFontBold, TRUE);

    RefreshWaitingList(wnd);
    ShowWindow(wnd, SW_SHOW);
    UpdateWindow(wnd);
}

static AddonSelection g_currentAddons;
static int ShowQuantityPopup(HWND parent, HINSTANCE hInst, int menuIndex, int defaultQty = 1, const AddonSelection* initialAddons = nullptr, bool isEditMode = false);
static void OpenAddonsPopupForSelected(HWND hwnd);

static std::wstring BuildOrderLineName(const MenuItem& item, const AddonSelection& addons) {
    std::wstring finalName = item.name;
    if (item.code <= 5) {
        std::vector<std::wstring> addonNames;
        if (addons.toyo) addonNames.push_back(L"Toyo & Calamansi");
        if (addons.friedGarlic) addonNames.push_back(L"Fried Garlic");
        if (addons.chiliGarlic) addonNames.push_back(L"Chili Garlic");
        if (addons.extraRice && item.code == 5) addonNames.push_back(L"Extra Rice");

        if (!addonNames.empty()) {
            finalName += L" (w/ ";
            for (size_t i = 0; i < addonNames.size(); ++i) {
                if (i > 0) finalName += L", ";
                finalName += addonNames[i];
            }
            finalName += L")";
        }
    } else if (item.code == 7) {
        std::wstring flavor = addons.sodaFlavor.empty() ? L"Coke Mismo" : addons.sodaFlavor;
        finalName = L"Softdrinks (" + flavor + L")";
    }
    return finalName;
}

static void AddItemToCartWithAddons(int menuIndex, int qty, const AddonSelection& addons) {
    if (menuIndex < 0 || menuIndex >= (int)g_menu.size() || qty <= 0) return;
    const MenuItem& item = g_menu[menuIndex];
    std::wstring finalName = BuildOrderLineName(item, addons);

    double finalUnitPrice = item.price;

    auto it = std::find_if(g_cart.begin(), g_cart.end(),
                [&](const OrderLine& ol) {
                    return ol.code == item.code &&
                           ol.name == finalName;
                });
    if (it != g_cart.end()) {
        it->quantity += qty;
    } else {
        OrderLine ol;
        ol.code = item.code;
        ol.name = finalName;
        ol.unitPrice = finalUnitPrice;
        ol.quantity = qty;
        ol.addons = addons;
        g_cart.push_back(ol);
    }
    RefreshOrderList();
    SetStatus(L"Added " + std::to_wstring(qty) + L" x " + finalName, false);
}

static void EditSelectedCartItem(HWND hwnd) {
    int sel = ListView_GetNextItem(g_hOrderList, -1, LVNI_SELECTED);
    if (sel < 0 || sel >= (int)g_cart.size()) {
        SetStatus(L"Select an item in Current Order to edit.", true);
        return;
    }
    OrderLine& target = g_cart[sel];
    int menuIndex = -1;
    for (int i = 0; i < (int)g_menu.size(); ++i) {
        if (g_menu[i].code == target.code) {
            menuIndex = i;
            break;
        }
    }
    if (menuIndex < 0) return;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE);
    int newQty = ShowQuantityPopup(hwnd, hInst, menuIndex, target.quantity, &target.addons, true);
    if (newQty > 0) {
        target.quantity = newQty;
        target.addons = g_currentAddons;
        target.name = BuildOrderLineName(g_menu[menuIndex], g_currentAddons);
        RefreshOrderList();
        ListView_SetItemState(g_hOrderList, sel, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        SetStatus(L"Updated order line: " + std::to_wstring(newQty) + L" x " + target.name, false);
    }
}

static void AddItemToCart(int menuIndex, int qty) {
    AddonSelection noAddons;
    AddItemToCartWithAddons(menuIndex, qty, noAddons);
}

static void AddSelectedItemToCart(HWND hwnd) {
    OpenAddonsPopupForSelected(hwnd);
}

static void AdjustMainQty(int delta) {
    wchar_t qtyBuf[16];
    GetWindowTextW(g_hQtyEdit, qtyBuf, 16);
    int qty = (wcslen(qtyBuf) > 0) ? _wtoi(qtyBuf) : 1;
    qty += delta;
    if (qty < 1) qty = 1;
    if (qty > 999) qty = 999;
    wchar_t buf[16]; swprintf(buf, 16, L"%d", qty);
    SetWindowTextW(g_hQtyEdit, buf);
}

static void RemoveSelectedFromCart() {
    int sel = ListView_GetNextItem(g_hOrderList, -1, LVNI_SELECTED);
    if (sel < 0 || sel >= (int)g_cart.size()) {
        SetStatus(L"Select an order line to remove.", true);
        return;
    }
    g_cart.erase(g_cart.begin() + sel);
    RefreshOrderList();
    SetStatus(L"Item removed from order.", false);
}

static void ClearCart() {
    g_cart.clear();
    RefreshOrderList();
    SetWindowTextW(g_hPaymentEdit, L"");
    SetStatus(L"Order cleared.", false);
}

static void LogTransaction(const Transaction& txn) {
    FILE* f = _wfopen(LOG_FILE, L"a, ccs=UTF-8");
    if (!f) return;
    fwprintf(f, L"================================================\r\n");
    fwprintf(f, L"Transaction No: %d\r\n", txn.number);
    fwprintf(f, L"Waiting No    : %d\r\n", txn.waitingNumber);
    fwprintf(f, L"Receipt QR    : %ls\r\n", txn.receiptCode.c_str());
    fwprintf(f, L"Order Type    : %ls\r\n", txn.orderType.c_str());
    fwprintf(f, L"Date/Time     : %ls\r\n", txn.timestamp.c_str());
    fwprintf(f, L"Payment Method: %ls\r\n", txn.paymentMethod.c_str());
    for (const auto& line : txn.items) {
        fwprintf(f, L"  %d x %ls @ P%.2f = P%.2f\r\n",
                 line.quantity, line.name.c_str(), line.unitPrice, line.lineTotal());
    }
    fwprintf(f, L"Subtotal      : P%.2f\r\n", txn.subtotal);
    fwprintf(f, L"Discount      : %ls %.2f%% (-P%.2f)\r\n", txn.discountName.c_str(), txn.discountPercent, txn.discountAmount);
    fwprintf(f, L"Total         : P%.2f\r\n", txn.totalAmount);
    fwprintf(f, L"Amount Paid   : P%.2f\r\n", txn.amountPaid);
    fwprintf(f, L"Change        : P%.2f\r\n", txn.change);
    fwprintf(f, L"================================================\r\n\r\n");
    fclose(f);
}

static void DoCheckout(HWND hwnd) {
    if (g_cart.empty()) {
        SetStatus(L"Cart is empty. Add items before checking out.", true);
        MessageBoxW(hwnd, L"Your order cart is currently empty!\n\nPlease add items to the order before clicking Complete Sale.", L"Empty Order", MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring shortage;
    if (!HasEnoughStockForCart(g_cart, shortage)) {
        SetStatus(L"Cannot complete sale: " + shortage, true);
        MessageBoxW(hwnd, (L"Cannot complete sale due to stock shortage:\n\n" + shortage + L"\n\nPlease restock in Inventory / Stocks or modify the order.").c_str(), L"Insufficient Stock", MB_OK | MB_ICONWARNING);
        return;
    }
    double subtotal = CurrentSubtotal();
    std::wstring discountName = SelectedDiscountName();
    double discountPercent = SelectedDiscountPercent();
    double discountAmount = subtotal * discountPercent / 100.0;
    double total = subtotal - discountAmount;
    bool ok = false;
    double paid = ParseMoneyInput(g_hPaymentEdit, ok);
    if (!ok || paid <= 0.0) {
        SetStatus(L"Enter a valid payment amount.", true);
        MessageBoxW(hwnd, L"Please enter a valid payment amount.\n\nEnter the cash or amount received from the customer (e.g., 50, 100, 500).", L"Invalid Payment Amount", MB_OK | MB_ICONWARNING);
        SetFocus(g_hPaymentEdit);
        return;
    }
    if (paid < total) {
        double diff = total - paid;
        SetStatus(L"Insufficient payment - amount is less than the total.", true);
        std::wstring msg = L"Insufficient Payment Amount!\n\n"
                           L"Order Total : " + Money(total) + L"\n"
                           L"Amount Paid : " + Money(paid) + L"\n"
                           L"Short by    : " + Money(diff) + L"\n\n"
                           L"Please collect the remaining amount from the customer before completing the sale.";
        MessageBoxW(hwnd, msg.c_str(), L"Payment Error - Insufficient Amount", MB_OK | MB_ICONSTOP);
        SetFocus(g_hPaymentEdit);
        return;
    }
    double change = paid - total;
    std::wstring method = (IsDlgButtonChecked(hwnd, IDC_PAY_GCASH) == BST_CHECKED) ? L"GCash" : L"Cash";
    std::wstring orderType = (IsDlgButtonChecked(hwnd, IDC_ORDER_TAKEOUT) == BST_CHECKED) ? L"Take-Out" : L"Dine-In";

    Transaction txn;
    txn.number = g_nextTxnNo++;
    txn.waitingNumber = g_nextWaitingNumber++;
    txn.receiptCode = CreateReceiptCode();
    txn.timestamp = NowTimestamp();
    txn.items = g_cart;
    txn.subtotal = subtotal;
    txn.discountName = discountName;
    txn.discountPercent = discountPercent;
    txn.discountAmount = discountAmount;
    txn.totalAmount = total;
    txn.amountPaid = paid;
    txn.change = change;
    txn.paymentMethod = method;
    txn.orderType = orderType;
    g_history.push_back(txn);
    LogTransaction(txn);
    DeductStockForCart(g_cart);
    PopulateMenuList();
    SyncMenuStatusToSupabase();
    bool qrCreated = GenerateReceiptQr(txn.receiptCode);
    g_latestReceiptCode = txn.receiptCode;
    g_latestReceiptQrPath = qrCreated ? L"receipt_qr_" + txn.receiptCode + L".png" : L"";
    bool receiptStored = StoreReceiptInSupabase(txn);

    WaitingEntry waitEntry;
    waitEntry.waitingNumber = txn.waitingNumber;
    waitEntry.itemsSummary = L"[" + orderType + L"] " + BuildItemsSummary(txn.items);
    waitEntry.status = L"preparing";
    waitEntry.createdAt = txn.timestamp;
    g_waitingQueue.push_back(waitEntry);
    SyncNewWaitingEntry(txn.waitingNumber, waitEntry.itemsSummary);

    SetWindowTextW(g_hChangeLabel, (L"Change: " + Money(change)).c_str());

    std::wstringstream receipt;
    receipt << L"MANG DELFIN SIOMAI HOUSE\r\nOFFICIAL RECEIPT\r\n";
    receipt << L"------------------------------------------\r\n";
    receipt << L"Txn #" << txn.number << L"   " << txn.timestamp << L"\r\n";
    receipt << L"WAITING NUMBER: " << txn.waitingNumber << L" (" << orderType << L")\r\n";
    receipt << L"Order Type:     " << orderType << L"\r\n";
    receipt << L"Receipt QR:     " << txn.receiptCode << L"\r\n";
    receipt << L"Payment Method: " << method << L"\r\n";
    receipt << L"------------------------------------------\r\n";
    for (const auto& line : txn.items) {
        receipt << line.quantity << L" x " << line.name << L"   "
                << Money(line.lineTotal()) << L"\r\n";
    }
    receipt << L"------------------------------------------\r\n";
    receipt << L"Subtotal:    " << Money(subtotal) << L"\r\n";
    if (discountAmount > 0.0) receipt << L"Discount (" << discountName << L" " << discountPercent << L"%): -" << Money(discountAmount) << L"\r\n";
    receipt << L"Total:       " << Money(total) << L"\r\n";
    receipt << L"Amount Paid: " << Money(paid) << L"\r\n";
    receipt << L"Change:      " << Money(change) << L"\r\n";
    receipt << L"------------------------------------------\r\n";
    receipt << (qrCreated ? L"Click Get Receipt to show the customer QR code.\r\n" : L"QR image could not be created.\r\n");
    receipt << (receiptStored ? L"Receipt saved to Supabase.\r\n" : L"Receipt saved locally; Supabase upload failed.\r\n");
    receipt << L"Salamat po! Balik ka ulit!";

    MessageBoxW(hwnd, receipt.str().c_str(), L"Sale Complete", MB_OK | MB_ICONINFORMATION);

    g_cart.clear();
    RefreshOrderList();
    SetWindowTextW(g_hPaymentEdit, L"");
    SendMessageW(g_hDiscountCombo, CB_SETCURSEL, 0, 0);
    SetWindowTextW(g_hCustomDiscountEdit, L"");
    UpdateDiscountInputState();
    CheckRadioButton(hwnd, IDC_PAY_CASH, IDC_PAY_GCASH, IDC_PAY_CASH);
    UpdatePricingDisplay();
    SetStatus(L"Waiting #" + std::to_wstring(txn.waitingNumber) + L" / Transaction #" + std::to_wstring(txn.number) + L" completed and saved.", false);
}

static int g_qtyPopupValue = 1;
static int g_qtyPopupResult = -1;
static int g_qtyPopupMenuIndex = -1;
static HWND g_hQtyPopupDisplay = nullptr;
static HWND g_hAddonTotalDisplay = nullptr;
static HWND g_hToyoCheck = nullptr;
static HWND g_hFriedGarlicCheck = nullptr;
static HWND g_hChiliGarlicCheck = nullptr;
static HWND g_hExtraRiceCheck = nullptr;

static HWND g_hSodaCokeRadio = nullptr;
static HWND g_hSodaSpriteRadio = nullptr;
static HWND g_hSodaRoyalRadio = nullptr;
static HWND g_hSodaLemonRadio = nullptr;
static HWND g_hSodaRCRadio = nullptr;

static void UpdateQtyPopupDisplay() {
    wchar_t buf[16]; swprintf(buf, 16, L"%d", g_qtyPopupValue);
    if (g_hQtyPopupDisplay) SetWindowTextW(g_hQtyPopupDisplay, buf);

    if (g_qtyPopupMenuIndex >= 0 && g_qtyPopupMenuIndex < (int)g_menu.size()) {
        const auto& item = g_menu[g_qtyPopupMenuIndex];
        double itemTotal = item.price * g_qtyPopupValue;
        if (g_hAddonTotalDisplay) {
            SetWindowTextW(g_hAddonTotalDisplay, (L"Total: " + Money(itemTotal)).c_str());
        }
    }
}

static LRESULT CALLBACK QtyPopupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_POP_MINUS) {
                if (g_qtyPopupValue > 1) g_qtyPopupValue--;
                UpdateQtyPopupDisplay();
            } else if (id == IDC_POP_PLUS) {
                if (g_qtyPopupValue < 999) g_qtyPopupValue++;
                UpdateQtyPopupDisplay();
            } else if (id == IDC_POP_ADD) {
                g_qtyPopupResult = g_qtyPopupValue;
                g_currentAddons.toyo = (g_hToyoCheck && SendMessageW(g_hToyoCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_currentAddons.friedGarlic = (g_hFriedGarlicCheck && SendMessageW(g_hFriedGarlicCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_currentAddons.chiliGarlic = (g_hChiliGarlicCheck && SendMessageW(g_hChiliGarlicCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);
                g_currentAddons.extraRice = (g_hExtraRiceCheck && SendMessageW(g_hExtraRiceCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);

                if (g_hSodaCokeRadio && SendMessageW(g_hSodaCokeRadio, BM_GETCHECK, 0, 0) == BST_CHECKED) g_currentAddons.sodaFlavor = L"Coke Mismo";
                else if (g_hSodaSpriteRadio && SendMessageW(g_hSodaSpriteRadio, BM_GETCHECK, 0, 0) == BST_CHECKED) g_currentAddons.sodaFlavor = L"Sprite";
                else if (g_hSodaRoyalRadio && SendMessageW(g_hSodaRoyalRadio, BM_GETCHECK, 0, 0) == BST_CHECKED) g_currentAddons.sodaFlavor = L"Royal";
                else if (g_hSodaLemonRadio && SendMessageW(g_hSodaLemonRadio, BM_GETCHECK, 0, 0) == BST_CHECKED) g_currentAddons.sodaFlavor = L"Lemon";
                else if (g_hSodaRCRadio && SendMessageW(g_hSodaRCRadio, BM_GETCHECK, 0, 0) == BST_CHECKED) g_currentAddons.sodaFlavor = L"RC Cola";

                DestroyWindow(hwnd);
            } else if (id == IDC_POP_CANCEL) {
                g_qtyPopupResult = -1;
                DestroyWindow(hwnd);
            }
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(30, 30, 30));
            static HBRUSH bg = CreateSolidBrush(RGB(255, 255, 255));
            return (LRESULT)bg;
        }
        case WM_ERASEBKGND: {
            HDC hdc = (HDC)wParam;
            RECT rc; GetClientRect(hwnd, &rc);
            HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(hdc, &rc, brush);
            DeleteObject(brush);
            return 1;
        }
        case WM_CLOSE:
            g_qtyPopupResult = -1;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static int ShowQuantityPopup(HWND parent, HINSTANCE hInst, int menuIndex, int defaultQty, const AddonSelection* initialAddons, bool isEditMode) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = QtyPopupWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"MangDelfinQtyPopup";
        RegisterClassExW(&wc);
        registered = true;
    }

    g_qtyPopupMenuIndex = menuIndex;
    g_qtyPopupValue = (defaultQty > 0) ? defaultQty : 1;
    g_qtyPopupResult = -1;
    g_currentAddons = initialAddons ? *initialAddons : AddonSelection{};
    const MenuItem& item = g_menu[menuIndex];
    bool isSiomai = (item.code <= 5);
    bool isSiomaiRice = (item.code == 5);
    bool isSoda = (item.code == 7);

    int W = 360;
    int H = isSiomaiRice ? 390 : (isSiomai ? 360 : (isSoda ? 390 : 230));
    RECT pr; GetWindowRect(parent, &pr);
    int x = pr.left + ((pr.right - pr.left) - W) / 2;
    int y = pr.top + ((pr.bottom - pr.top) - H) / 2;

    const wchar_t* titleText = isEditMode
        ? L"Edit Order Item"
        : (isSiomai ? L"Select Quantity & Toppings" : (isSoda ? L"Select Soda Flavor" : L"Select Quantity"));

    HWND popup = CreateWindowExW(WS_EX_DLGMODALFRAME, L"MangDelfinQtyPopup",
        titleText,
        WS_POPUP | WS_CAPTION | WS_SYSMENU, x, y, W, H, parent, nullptr, hInst, nullptr);

    auto mkStatic = [&](const wchar_t* text, int cx, int cy, int cw, int ch, HFONT font, DWORD align = SS_CENTER) {
        HWND h_ = CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE | align,
            cx, cy, cw, ch, popup, nullptr, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)font, TRUE);
        return h_;
    };
    auto mkButton = [&](const wchar_t* text, int cx, int cy, int cw, int ch, int id, HFONT font) {
        HWND h_ = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            cx, cy, cw, ch, popup, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)font, TRUE);
        return h_;
    };
    auto mkCheck = [&](const wchar_t* text, int cx, int cy, int cw, int ch, int id) {
        HWND h_ = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
            cx, cy, cw, ch, popup, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
        return h_;
    };
    auto mkRadio = [&](const wchar_t* text, int rx, int ry, int rw, int rh, int id, bool first = false) {
        HWND h_ = CreateWindowExW(0, L"BUTTON", text,
            WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | (first ? WS_GROUP : 0),
            rx, ry, rw, rh, popup, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
        return h_;
    };

    mkStatic(item.name.c_str(), 20, 12, 320, 24, g_hFontBold, SS_CENTER);
    mkStatic((L"Price: " + Money(item.price)).c_str(), 20, 36, 320, 20, g_hFontNormal, SS_CENTER);

    mkButton(L"-", 65, 64, 45, 38, IDC_POP_MINUS, g_hFontHuge);
    g_hQtyPopupDisplay = mkStatic(std::to_wstring(g_qtyPopupValue).c_str(), 120, 64, 120, 38, g_hFontHuge, SS_CENTER);
    mkButton(L"+", 250, 64, 45, 38, IDC_POP_PLUS, g_hFontHuge);

    g_hToyoCheck = nullptr;
    g_hFriedGarlicCheck = nullptr;
    g_hChiliGarlicCheck = nullptr;
    g_hExtraRiceCheck = nullptr;

    g_hSodaCokeRadio = nullptr;
    g_hSodaSpriteRadio = nullptr;
    g_hSodaRoyalRadio = nullptr;
    g_hSodaLemonRadio = nullptr;
    g_hSodaRCRadio = nullptr;

    int nextY = 112;
    if (isSiomai) {
        int gbH = isSiomaiRice ? 150 : 122;
        CreateWindowExW(0, L"BUTTON", L"Free Toppings && Condiments", WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
            20, nextY, 320, gbH, popup, nullptr, hInst, nullptr);

        g_hToyoCheck = mkCheck(L"Toyo && Calamansi Dip (Free)", 35, nextY + 24, 290, 22, IDC_ADDON_TOYO);
        SendMessageW(g_hToyoCheck, BM_SETCHECK, (!initialAddons || initialAddons->toyo) ? BST_CHECKED : BST_UNCHECKED, 0);

        g_hFriedGarlicCheck = mkCheck(L"Fried Garlic Topping (Free)", 35, nextY + 50, 290, 22, IDC_ADDON_FRIED_GARLIC);
        SendMessageW(g_hFriedGarlicCheck, BM_SETCHECK, (!initialAddons || initialAddons->friedGarlic) ? BST_CHECKED : BST_UNCHECKED, 0);

        g_hChiliGarlicCheck = mkCheck(L"Chili Garlic Sauce (Free)", 35, nextY + 76, 290, 22, IDC_ADDON_CHILI_GARLIC);
        SendMessageW(g_hChiliGarlicCheck, BM_SETCHECK, (!initialAddons || initialAddons->chiliGarlic) ? BST_CHECKED : BST_UNCHECKED, 0);

        if (isSiomaiRice) {
            g_hExtraRiceCheck = mkCheck(L"Extra Rice (Free)", 35, nextY + 102, 290, 22, IDC_ADDON_EXTRA_RICE);
            SendMessageW(g_hExtraRiceCheck, BM_SETCHECK, (initialAddons && initialAddons->extraRice) ? BST_CHECKED : BST_UNCHECKED, 0);
        }

        nextY += gbH + 10;
    } else if (isSoda) {
        int gbH = 150;
        CreateWindowExW(0, L"BUTTON", L"Select Soda Brand / Flavor", WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
            20, nextY, 320, gbH, popup, nullptr, hInst, nullptr);

        g_hSodaCokeRadio = mkRadio(L"Coke Mismo", 35, nextY + 24, 260, 20, IDC_SODA_COKE, true);
        g_hSodaSpriteRadio = mkRadio(L"Sprite", 35, nextY + 48, 260, 20, IDC_SODA_SPRITE);
        g_hSodaRoyalRadio = mkRadio(L"Royal", 35, nextY + 72, 260, 20, IDC_SODA_ROYAL);
        g_hSodaLemonRadio = mkRadio(L"Lemon", 35, nextY + 96, 260, 20, IDC_SODA_LEMON);
        g_hSodaRCRadio = mkRadio(L"RC Cola", 35, nextY + 120, 260, 20, IDC_SODA_RC);

        std::wstring flavor = initialAddons ? initialAddons->sodaFlavor : L"Coke Mismo";
        if (flavor == L"Sprite") SendMessageW(g_hSodaSpriteRadio, BM_SETCHECK, BST_CHECKED, 0);
        else if (flavor == L"Royal") SendMessageW(g_hSodaRoyalRadio, BM_SETCHECK, BST_CHECKED, 0);
        else if (flavor == L"Lemon") SendMessageW(g_hSodaLemonRadio, BM_SETCHECK, BST_CHECKED, 0);
        else if (flavor == L"RC Cola") SendMessageW(g_hSodaRCRadio, BM_SETCHECK, BST_CHECKED, 0);
        else SendMessageW(g_hSodaCokeRadio, BM_SETCHECK, BST_CHECKED, 0);

        nextY += gbH + 10;
    }

    g_hAddonTotalDisplay = mkStatic((L"Total: " + Money(item.price * g_qtyPopupValue)).c_str(), 20, nextY, 320, 22, g_hFontBold, SS_CENTER);
    nextY += 28;

    mkButton(isEditMode ? L"Save Changes" : L"Add to Order", 30, nextY, 140, 34, IDC_POP_ADD, g_hFontBold);
    mkButton(L"Cancel", 190, nextY, 140, 34, IDC_POP_CANCEL, g_hFontNormal);

    UpdateQtyPopupDisplay();

    EnableWindow(parent, FALSE);
    ShowWindow(popup, SW_SHOW);
    SetForegroundWindow(popup);

    MSG msg{};
    while (IsWindow(popup) && GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);
    return g_qtyPopupResult;
}

static void OpenAddonsPopupForSelected(HWND hwnd) {
    int sel = ListView_GetNextItem(g_hMenuList, -1, LVNI_SELECTED);
    if (sel < 0) {
        SetStatus(L"Please select an item from the menu first.", true);
        return;
    }
    wchar_t qtyBuf[16];
    GetWindowTextW(g_hQtyEdit, qtyBuf, 16);
    int initQty = (wcslen(qtyBuf) > 0) ? _wtoi(qtyBuf) : 1;
    if (initQty < 1) initQty = 1;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE);
    int qty = ShowQuantityPopup(hwnd, hInst, sel, initQty);
    if (qty > 0) {
        AddItemToCartWithAddons(sel, qty, g_currentAddons);
        SetWindowTextW(g_hQtyEdit, L"1");
    }
}

static std::wstring BuildDayReceiptText(const std::wstring& dateStr) {
    std::vector<const Transaction*> dayTxns;
    for (const auto& txn : g_history) {
        if (DatePart(txn.timestamp) == dateStr) dayTxns.push_back(&txn);
    }

    if (dayTxns.empty()) {
        return L"(" + FormatLongDate(dateStr) + L")\r\n\r\nNo transactions recorded for this date.";
    }

    std::wstringstream out;
    out << L"(" << FormatLongDate(dateStr) << L")\r\n\r\n";

    double dayTotal = 0.0;
    int orderNum = 1;
    for (const auto* txnPtr : dayTxns) {
        const Transaction& txn = *txnPtr;
        out << L"Waiting #" << txn.waitingNumber << L" / Order " << orderNum << L":\r\n";
        for (const auto& line : txn.items) {
            out << L"    " << line.name << L": " << Money(line.lineTotal())
                << L" (" << line.quantity << (line.quantity == 1 ? L" pc)" : L" pcs)") << L"\r\n";
        }
        out << L"\r\n";
        if (txn.discountAmount > 0.0) out << L"Discount (" << txn.discountName << L"): -" << Money(txn.discountAmount) << L"\r\n";
        out << L"Total: " << Money(txn.totalAmount) << L"\r\n";
        out << L"Payment Method: " << txn.paymentMethod << L"\r\n";
        out << L"Payment: " << Money(txn.amountPaid) << L"\r\n";
        out << L"Change: " << Money(txn.change) << L"\r\n\r\n";

        dayTotal += txn.totalAmount;
        orderNum++;
    }

    out << L"------------------------------------------\r\n";
    out << L"Day Total (" << dayTxns.size() << L" order" << (dayTxns.size() == 1 ? L"" : L"s")
        << L"): " << Money(dayTotal) << L"\r\n\r\n";
    out << L"(Full history also saved permanently in transactions_log.txt)";
    return out.str();
}

static void RefreshHistoryDisplay(HWND histWnd) {
    HWND dtp = GetDlgItem(histWnd, IDC_HISTORY_DATE);
    HWND edit = GetDlgItem(histWnd, IDC_HISTORY_EDIT);
    SYSTEMTIME st{};
    DateTime_GetSystemtime(dtp, &st);
    std::wstring dateStr = YmdFromSystemTime(st);
    SetWindowTextW(edit, BuildDayReceiptText(dateStr).c_str());
}

static LRESULT CALLBACK HistoryWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NOTIFY: {
            LPNMHDR nm = (LPNMHDR)lParam;
            if (nm->idFrom == IDC_HISTORY_DATE && nm->code == DTN_DATETIMECHANGE) {
                RefreshHistoryDisplay(hwnd);
            }
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_SIZE: {
            HWND edit = GetDlgItem(hwnd, IDC_HISTORY_EDIT);
            RECT rc; GetClientRect(hwnd, &rc);
            MoveWindow(edit, 10, 46, rc.right - 20, rc.bottom - 56, TRUE);
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void ShowHistoryWindow(HWND parent) {
    static bool registered = false;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(parent, GWLP_HINSTANCE);
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = HistoryWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"MangDelfinHistoryWnd";
        RegisterClassExW(&wc);
        registered = true;
    }

    HWND hist = CreateWindowExW(0, L"MangDelfinHistoryWnd", L"Sales History",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 520, 500,
        parent, nullptr, hInst, nullptr);

    HWND lbl = CreateWindowExW(0, L"STATIC", L"Select Date:",
        WS_CHILD | WS_VISIBLE, 10, 14, 80, 20, hist, nullptr, hInst, nullptr);
    SendMessageW(lbl, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    HWND dtp = CreateWindowExW(0, DATETIMEPICK_CLASSW, L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | DTS_SHORTDATEFORMAT,
        95, 10, 200, 26, hist, (HMENU)(INT_PTR)IDC_HISTORY_DATE, hInst, nullptr);
    SendMessageW(dtp, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    SYSTEMTIME initSt{};
    if (!g_history.empty() && ParseYmdToSystemTime(DatePart(g_history.back().timestamp), initSt)) {

    } else {
        GetLocalTime(&initSt);
    }
    DateTime_SetSystemtime(dtp, GDT_VALID, &initSt);

    HWND edit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        10, 46, 480, 384, hist, (HMENU)IDC_HISTORY_EDIT, hInst, nullptr);
    SendMessageW(edit, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    RefreshHistoryDisplay(hist);

    ShowWindow(hist, SW_SHOW);
    UpdateWindow(hist);
}

static std::vector<HWND> g_stockPanelCtrls;
static std::vector<HWND> g_orderPanelCtrls;

static void RefreshStockList(HWND list) {
    ListView_DeleteAllItems(list);
    for (size_t i = 0; i < g_stock.size(); i++) {
        const auto& s = g_stock[i];
        SetItemText(list, (int)i, 0, s.name);
        SetItemText(list, (int)i, 1, StockQuantityText(s));
        double lowThreshold = IsGulamanStock(s) ? 1.0 : LOW_STOCK_THRESHOLD;
        SetItemText(list, (int)i, 2, s.qty <= lowThreshold ? L"LOW - reorder soon" : L"OK");
    }
}

static void LogStockOrder(const StockOrder& order) {
    FILE* f = _wfopen(STOCK_ORDER_LOG_FILE, L"a, ccs=UTF-8");
    if (!f) return;
    fwprintf(f, L"------------------------------------------------\r\n");
    fwprintf(f, L"Order No  : %d\r\n", order.number);
    fwprintf(f, L"Date/Time : %ls\r\n", order.timestamp.c_str());
    fwprintf(f, L"Item      : %ls\r\n", order.itemName.c_str());
    fwprintf(f, L"Quantity  : %d\r\n", order.qty);
    if (!order.note.empty()) fwprintf(f, L"Note      : %ls\r\n", order.note.c_str());
    fwprintf(f, L"------------------------------------------------\r\n\r\n");
    fclose(f);
}

static void RefreshOrderHistList(HWND list) {
    ListView_DeleteAllItems(list);
    for (size_t i = 0; i < g_stockOrders.size(); i++) {
        const auto& o = g_stockOrders[i];
        SetItemText(list, (int)i, 0, o.timestamp);
        SetItemText(list, (int)i, 1, o.itemName);
        wchar_t qtyBuf[16]; swprintf(qtyBuf, 16, L"%d", o.qty);
        SetItemText(list, (int)i, 2, qtyBuf);
        SetItemText(list, (int)i, 3, o.note);
    }
}

static void SetPanelVisible(std::vector<HWND>& ctrls, bool visible) {
    for (HWND h : ctrls) ShowWindow(h, visible ? SW_SHOW : SW_HIDE);
}

static void SelectInventoryTab(HWND invWnd, int tabIndex) {
    SetPanelVisible(g_stockPanelCtrls, tabIndex == 0);
    SetPanelVisible(g_orderPanelCtrls, tabIndex == 1);
}

static void ResetDefaultStock() {
    for (auto& s : g_stock) {
        s.qty = (s.code == 8) ? 5.0 : 50.0;
    }
    SaveStockToFile();
    PopulateMenuList();
    SyncMenuStatusToSupabase();
}

static void ResetDatabaseData(HWND hwnd) {
    int confirm = MessageBoxW(
        hwnd,
        L"This will permanently erase:\n"
        L"- All sales history & transactions_log.txt\n"
        L"- All stock orders & stock_orders_log.txt\n"
        L"- Waiting queue & QR receipt files\n"
        L"- Supabase cloud receipts & waiting_queue tables\n"
        L"- Reset all stock levels to default\n\n"
        L"Are you sure you want to start fresh?",
        L"Reset All Database Data",
        MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    if (confirm != IDYES) return;

    g_history.clear();
    g_waitingQueue.clear();
    g_stockOrders.clear();
    g_cart.clear();
    g_latestReceiptCode.clear();
    g_latestReceiptQrPath.clear();
    g_nextTxnNo = 1;
    g_nextWaitingNumber = 1;
    g_nextStockOrderNo = 1;

    if (FILE* f = _wfopen(LOG_FILE, L"w, ccs=UTF-8")) fclose(f);
    if (FILE* f = _wfopen(STOCK_ORDER_LOG_FILE, L"w, ccs=UTF-8")) fclose(f);

    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(L"receipt_qr_*.png", &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            DeleteFileW(fd.cFileName);
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    ResetDefaultStock();

    std::string resp;
    std::wstring extraHeaders = L"x-pos-sync-key: " + std::wstring(POS_SYNC_KEY) + L"\r\n";
    bool cloudOk = SupabaseRequest(L"POST", L"/functions/v1/reset-db", "{}", resp, extraHeaders);

    RefreshOrderList();
    if (g_hPaymentEdit) SetWindowTextW(g_hPaymentEdit, L"");
    HWND stockList = GetDlgItem(hwnd, IDC_STOCK_LIST);
    if (stockList) RefreshStockList(stockList);
    HWND orderHist = GetDlgItem(hwnd, IDC_ORDER_LIST_HIST);
    if (orderHist) RefreshOrderHistList(orderHist);

    if (cloudOk) {
        SetStatus(L"Database & stocks reset to fresh state (local + cloud).", false);
        MessageBoxW(hwnd, L"All local and Supabase cloud database data have been reset to a fresh state.", L"Database Reset Complete", MB_OK | MB_ICONINFORMATION);
    } else {
        SetStatus(L"Local data reset, but cloud reset failed.", true);
        MessageBoxW(hwnd, L"Local database, logs, and stocks were reset, but resetting Supabase cloud tables failed. Check internet connection and try again.", L"Partial Reset", MB_OK | MB_ICONWARNING);
    }
}

static LRESULT CALLBACK InventoryWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NOTIFY: {
            LPNMHDR nm = (LPNMHDR)lParam;
            if (nm->idFrom == IDC_INV_TAB && nm->code == TCN_SELCHANGE) {
                HWND tab = nm->hwndFrom;
                int sel = TabCtrl_GetCurSel(tab);
                SelectInventoryTab(hwnd, sel);
            }
            return 0;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int notification = HIWORD(wParam);
            if (id == IDC_ORDER_MENU_COMBO && notification == CBN_SELCHANGE) {
                HWND menuCombo = GetDlgItem(hwnd, IDC_ORDER_MENU_COMBO);
                int selection = (int)SendMessageW(menuCombo, CB_GETCURSEL, 0, 0);
                int menuCode = selection == CB_ERR ? 0 :
                    (int)SendMessageW(menuCombo, CB_GETITEMDATA, selection, 0);
                PopulateIngredientCombo(GetDlgItem(hwnd, IDC_ORDER_NAME_EDIT), menuCode);
                return 0;
            }
            if (id == IDC_STOCK_RESTOCK_BTN || id == IDC_STOCK_SET_BTN) {
                HWND list = GetDlgItem(hwnd, IDC_STOCK_LIST);
                int sel = ListView_GetNextItem(list, -1, LVNI_SELECTED);
                if (sel < 0) {
                    MessageBoxW(hwnd, L"Select an item in the list first.", L"Update Stock", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                wchar_t buf[16];
                GetWindowTextW(GetDlgItem(hwnd, IDC_STOCK_QTY_EDIT), buf, 16);
                if (wcslen(buf) == 0) {
                    MessageBoxW(hwnd, L"Enter a stock quantity first.", L"Update Stock", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                wchar_t* end = nullptr;
                double quantity = wcstod(buf, &end);
                if (end == buf || *end != L'\0' || quantity < 0) {
                    MessageBoxW(hwnd, L"Enter a valid stock quantity.", L"Update Stock", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                if (id == IDC_STOCK_RESTOCK_BTN && quantity <= 0) {
                    MessageBoxW(hwnd, L"Enter a restock quantity greater than 0.", L"Restock", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                if (id == IDC_STOCK_SET_BTN) g_stock[sel].qty = quantity;
                else g_stock[sel].qty += quantity;
                SaveStockToFile();
                RefreshStockList(list);
                PopulateMenuList();
                SyncMenuStatusToSupabase();
                SetWindowTextW(GetDlgItem(hwnd, IDC_STOCK_QTY_EDIT), L"");
            } else if (id == IDC_STOCK_RESET_BTN) {
                int confirm = MessageBoxW(hwnd, L"Reset all stock quantities to their default starting levels?", L"Reset Stock", MB_YESNO | MB_ICONQUESTION);
                if (confirm == IDYES) {
                    ResetDefaultStock();
                    RefreshStockList(GetDlgItem(hwnd, IDC_STOCK_LIST));
                    SetStatus(L"Stock reset to default values.", false);
                    MessageBoxW(hwnd, L"All stock quantities have been reset to default values.", L"Stock Reset", MB_OK | MB_ICONINFORMATION);
                }
            } else if (id == IDC_DB_RESET_BTN) {
                ResetDatabaseData(hwnd);
            } else if (id == IDC_ORDER_PLACE_BTN) {
                wchar_t nameBuf[128], qtyBuf[16], noteBuf[256];
                GetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_NAME_EDIT), nameBuf, 128);
                GetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_QTY_EDIT), qtyBuf, 16);
                GetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_NOTE_EDIT), noteBuf, 256);
                std::wstring name(nameBuf);
                int qty = (wcslen(qtyBuf) > 0) ? _wtoi(qtyBuf) : 0;
                if (name.empty() || qty <= 0) {
                    MessageBoxW(hwnd, L"Enter an ingredient name and a quantity greater than 0.",
                                L"Order Ingredients", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                StockOrder order;
                order.number = g_nextStockOrderNo++;
                order.timestamp = NowTimestamp();
                order.itemName = name;
                order.qty = qty;
                order.note = noteBuf;
                g_stockOrders.push_back(order);
                LogStockOrder(order);
                RefreshOrderHistList(GetDlgItem(hwnd, IDC_ORDER_LIST_HIST));
                SetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_NAME_EDIT), L"");
                SetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_QTY_EDIT), L"");
                SetWindowTextW(GetDlgItem(hwnd, IDC_ORDER_NOTE_EDIT), L"");
                MessageBoxW(hwnd, (L"Order #" + std::to_wstring(order.number) +
                    L" logged for " + std::to_wstring(qty) + L" x " + name).c_str(),
                    L"Order Placed", MB_OK | MB_ICONINFORMATION);
            }
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(30, 30, 30));
            static HBRUSH bg = CreateSolidBrush(RGB(250, 248, 245));
            return (LRESULT)bg;
        }
        case WM_ERASEBKGND: {
            HDC hdc = (HDC)wParam;
            RECT rc; GetClientRect(hwnd, &rc);
            HBRUSH brush = CreateSolidBrush(RGB(250, 248, 245));
            FillRect(hdc, &rc, brush);
            DeleteObject(brush);
            return 1;
        }
        case WM_CLOSE:
            g_stockPanelCtrls.clear();
            g_orderPanelCtrls.clear();
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void ShowInventoryWindow(HWND parent) {
    static bool registered = false;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(parent, GWLP_HINSTANCE);
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = InventoryWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wc.lpszClassName = L"MangDelfinInventoryWnd";
        RegisterClassExW(&wc);
        registered = true;
    }

    HWND inv = CreateWindowExW(0, L"MangDelfinInventoryWnd", L"Inventory & Stock Orders",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME, CW_USEDEFAULT, CW_USEDEFAULT,
        620, 560, parent, nullptr, hInst, nullptr);

    g_stockPanelCtrls.clear();
    g_orderPanelCtrls.clear();

    HWND tab = CreateWindowExW(0, WC_TABCONTROLW, L"",
        WS_CHILD | WS_VISIBLE, 15, 15, 570, 470, inv, (HMENU)(INT_PTR)IDC_INV_TAB, hInst, nullptr);
    SendMessageW(tab, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    TCITEMW tie{};
    tie.mask = TCIF_TEXT;
    tie.pszText = (LPWSTR)L"Today's Stock";
    TabCtrl_InsertItem(tab, 0, &tie);
    tie.pszText = (LPWSTR)L"Order Ingredients";
    TabCtrl_InsertItem(tab, 1, &tie);

    auto mkStatic2 = [&](const wchar_t* text, int x, int y, int w, int h) {
        HWND h_ = CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE,
            x, y, w, h, inv, nullptr, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
        return h_;
    };
    auto mkButton2 = [&](const wchar_t* text, int x, int y, int w, int h, int id) {
        HWND h_ = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            x, y, w, h, inv, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
        return h_;
    };
    auto mkEdit2 = [&](int x, int y, int w, int h, int id, DWORD extraStyle = 0) {
        HWND h_ = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | extraStyle, x, y, w, h, inv, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
        return h_;
    };

    HWND stockList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        30, 55, 540, 330, inv, (HMENU)(INT_PTR)IDC_STOCK_LIST, hInst, nullptr);
    ListView_SetExtendedListViewStyle(stockList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    AddColumn(stockList, 0, L"Item", 290);
    AddColumn(stockList, 1, L"In Stock", 100);
    AddColumn(stockList, 2, L"Status", 140);
    SendMessageW(stockList, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    RefreshStockList(stockList);
    g_stockPanelCtrls.push_back(stockList);

    HWND stockHint = mkStatic2(L"Select an item, then add stock or set it exactly. Gulaman uses gallons (example: 2.5):",
        30, 395, 540, 20);
    g_stockPanelCtrls.push_back(stockHint);
    HWND stockQtyLbl = mkStatic2(L"Quantity:", 30, 424, 80, 24);
    g_stockPanelCtrls.push_back(stockQtyLbl);
    HWND stockQtyEdit = mkEdit2(115, 421, 80, 26, IDC_STOCK_QTY_EDIT);
    g_stockPanelCtrls.push_back(stockQtyEdit);
    HWND stockRestockBtn = mkButton2(L"Add Stock", 205, 420, 95, 28, IDC_STOCK_RESTOCK_BTN);
    g_stockPanelCtrls.push_back(stockRestockBtn);
    HWND stockSetBtn = mkButton2(L"Set Exact Stock", 306, 420, 115, 28, IDC_STOCK_SET_BTN);
    g_stockPanelCtrls.push_back(stockSetBtn);
    HWND stockResetBtn = mkButton2(L"Reset Stock", 427, 420, 110, 28, IDC_STOCK_RESET_BTN);
    g_stockPanelCtrls.push_back(stockResetBtn);

    mkButton2(L"Reset All Database Data", 15, 492, 195, 28, IDC_DB_RESET_BTN);

    HWND oMenuLbl = mkStatic2(L"Menu item:", 30, 55, 120, 22);
    g_orderPanelCtrls.push_back(oMenuLbl);
    HWND oMenuCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        160, 52, 300, 300, inv, (HMENU)(INT_PTR)IDC_ORDER_MENU_COMBO, hInst, nullptr);
    SendMessageW(oMenuCombo, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    for (const auto& menuItem : g_menu) {
        int index = (int)SendMessageW(oMenuCombo, CB_ADDSTRING, 0, (LPARAM)menuItem.name.c_str());
        SendMessageW(oMenuCombo, CB_SETITEMDATA, index, menuItem.code);
    }
    SendMessageW(oMenuCombo, CB_SETCURSEL, 0, 0);
    g_orderPanelCtrls.push_back(oMenuCombo);

    HWND oNameLbl = mkStatic2(L"Ingredient:", 30, 90, 120, 22);
    g_orderPanelCtrls.push_back(oNameLbl);
    HWND oNameCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        160, 87, 300, 300, inv, (HMENU)(INT_PTR)IDC_ORDER_NAME_EDIT, hInst, nullptr);
    SendMessageW(oNameCombo, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    PopulateIngredientCombo(oNameCombo, g_menu.front().code);
    g_orderPanelCtrls.push_back(oNameCombo);

    HWND oQtyLbl = mkStatic2(L"Quantity:", 30, 125, 120, 22);
    g_orderPanelCtrls.push_back(oQtyLbl);
    HWND oQtyEdit = mkEdit2(160, 122, 100, 26, IDC_ORDER_QTY_EDIT, ES_NUMBER);
    g_orderPanelCtrls.push_back(oQtyEdit);

    HWND oNoteLbl = mkStatic2(L"Note (optional):", 30, 160, 120, 22);
    g_orderPanelCtrls.push_back(oNoteLbl);
    HWND oNoteEdit = mkEdit2(160, 157, 250, 26, IDC_ORDER_NOTE_EDIT);
    g_orderPanelCtrls.push_back(oNoteEdit);

    HWND oPlaceBtn = mkButton2(L"Place Order", 420, 122, 150, 28, IDC_ORDER_PLACE_BTN);
    g_orderPanelCtrls.push_back(oPlaceBtn);

    HWND oHistLbl = mkStatic2(L"Order History:", 30, 200, 150, 20);
    g_orderPanelCtrls.push_back(oHistLbl);
    HWND orderHistList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        30, 225, 540, 160, inv, (HMENU)(INT_PTR)IDC_ORDER_LIST_HIST, hInst, nullptr);
    ListView_SetExtendedListViewStyle(orderHistList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    AddColumn(orderHistList, 0, L"Date/Time", 165);
    AddColumn(orderHistList, 1, L"Item", 150);
    AddColumn(orderHistList, 2, L"Qty", 60);
    AddColumn(orderHistList, 3, L"Note", 155);
    SendMessageW(orderHistList, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    RefreshOrderHistList(orderHistList);
    g_orderPanelCtrls.push_back(orderHistList);

    SelectInventoryTab(inv, 0);
    TabCtrl_SetCurSel(tab, 0);

    ShowWindow(inv, SW_SHOW);
    UpdateWindow(inv);
}

static void RelayoutMainControls(HWND hwnd) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int W = rc.right - rc.left;
    int H = rc.bottom - rc.top;
    if (W <= 0 || H <= 0) return;

    if (W < 850) W = 850;
    if (H < 560) H = 560;

    int leftMargin = 20;
    int rightMargin = 20;
    int gap = 24;
    int availableWidth = W - leftMargin - rightMargin - gap;
    int leftWidth = availableWidth * 51 / 100;
    int rightWidth = availableWidth - leftWidth;
    int rightX = leftMargin + leftWidth + gap;

    if (W >= 1120) {
        int bW = 150;
        int totalBtnW = bW * 4 + 30;
        int startX = W - rightMargin - totalBtnW;
        if (startX < 460) startX = 460;
        if (g_hInventoryBtn) SetWindowPos(g_hInventoryBtn, nullptr, startX, 16, bW, 28, SWP_NOZORDER);
        if (g_hReceiptBtn) SetWindowPos(g_hReceiptBtn, nullptr, startX + bW + 10, 16, bW, 28, SWP_NOZORDER);
        if (g_hWaitingBtn) SetWindowPos(g_hWaitingBtn, nullptr, startX + (bW + 10) * 2, 16, bW, 28, SWP_NOZORDER);
        if (g_hFullscreenBtn) SetWindowPos(g_hFullscreenBtn, nullptr, startX + (bW + 10) * 3, 16, bW, 28, SWP_NOZORDER);
    } else {
        int bW = 145;
        int startX = W - rightMargin - (bW * 2 + 10);
        if (startX < 450) startX = 450;
        if (g_hInventoryBtn) SetWindowPos(g_hInventoryBtn, nullptr, startX, 12, bW, 24, SWP_NOZORDER);
        if (g_hReceiptBtn) SetWindowPos(g_hReceiptBtn, nullptr, startX + bW + 10, 12, bW, 24, SWP_NOZORDER);
        if (g_hWaitingBtn) SetWindowPos(g_hWaitingBtn, nullptr, startX, 40, bW, 24, SWP_NOZORDER);
        if (g_hFullscreenBtn) SetWindowPos(g_hFullscreenBtn, nullptr, startX + bW + 10, 40, bW, 24, SWP_NOZORDER);
    }

    int listTop = 92;
    int listBottomMargin = 225;
    int listHeight = H - listTop - listBottomMargin;
    if (listHeight < 180) listHeight = 180;

    if (g_hMenuHeader) SetWindowPos(g_hMenuHeader, nullptr, leftMargin, 68, 120, 20, SWP_NOZORDER);
    if (g_hMenuList) {
        SetWindowPos(g_hMenuList, nullptr, leftMargin, listTop, leftWidth, listHeight, SWP_NOZORDER);
        int colCode = 50;
        int colPrice = 80;
        int colStock = 75;
        int colItem = leftWidth - colCode - colPrice - colStock - 25;
        if (colItem < 120) colItem = 120;
        ListView_SetColumnWidth(g_hMenuList, 0, colCode);
        ListView_SetColumnWidth(g_hMenuList, 1, colItem);
        ListView_SetColumnWidth(g_hMenuList, 2, colPrice);
        ListView_SetColumnWidth(g_hMenuList, 3, colStock);
    }

    int y1 = listTop + listHeight + 8;
    if (g_hQtyLabel) SetWindowPos(g_hQtyLabel, nullptr, leftMargin, y1 + 3, 34, 22, SWP_NOZORDER);
    if (g_hQtyMinusBtn) SetWindowPos(g_hQtyMinusBtn, nullptr, leftMargin + 36, y1, 28, 26, SWP_NOZORDER);
    if (g_hQtyEdit) SetWindowPos(g_hQtyEdit, nullptr, leftMargin + 66, y1 + 1, 46, 24, SWP_NOZORDER);
    if (g_hQtyPlusBtn) SetWindowPos(g_hQtyPlusBtn, nullptr, leftMargin + 114, y1, 28, 26, SWP_NOZORDER);
    if (g_hAddBtn) SetWindowPos(g_hAddBtn, nullptr, leftMargin + 148, y1, 140, 26, SWP_NOZORDER);
    if (g_hHistoryBtn) SetWindowPos(g_hHistoryBtn, nullptr, leftMargin + 295, y1, 135, 26, SWP_NOZORDER);

    int y2 = y1 + 36;
    if (g_hTotalLabel) SetWindowPos(g_hTotalLabel, nullptr, leftMargin, y2, leftWidth, 30, SWP_NOZORDER);

    int y3 = y2 + 32;
    if (g_hDiscountLabel) SetWindowPos(g_hDiscountLabel, nullptr, leftMargin, y3, leftWidth, 22, SWP_NOZORDER);

    int y4 = y3 + 26;
    if (g_hDiscountTypeLabel) SetWindowPos(g_hDiscountTypeLabel, nullptr, leftMargin, y4 + 2, 70, 22, SWP_NOZORDER);
    if (g_hDiscountCombo) SetWindowPos(g_hDiscountCombo, nullptr, leftMargin + 72, y4, 160, 150, SWP_NOZORDER);
    if (g_hCustomDiscountEdit) SetWindowPos(g_hCustomDiscountEdit, nullptr, leftMargin + 238, y4, 60, 25, SWP_NOZORDER);
    if (g_hPercentLabel) SetWindowPos(g_hPercentLabel, nullptr, leftMargin + 302, y4 + 2, 22, 22, SWP_NOZORDER);

    if (g_hOrderHeader) SetWindowPos(g_hOrderHeader, nullptr, rightX, 68, 150, 20, SWP_NOZORDER);
    if (g_hOrderList) {
        SetWindowPos(g_hOrderList, nullptr, rightX, listTop, rightWidth, listHeight, SWP_NOZORDER);
        int oQty = 50;
        int oPrice = 75;
        int oAmt = 80;
        int oItem = rightWidth - oQty - oPrice - oAmt - 25;
        if (oItem < 120) oItem = 120;
        ListView_SetColumnWidth(g_hOrderList, 0, oItem);
        ListView_SetColumnWidth(g_hOrderList, 1, oQty);
        ListView_SetColumnWidth(g_hOrderList, 2, oPrice);
        ListView_SetColumnWidth(g_hOrderList, 3, oAmt);
    }

    if (g_hEditOrderBtn) SetWindowPos(g_hEditOrderBtn, nullptr, rightX, y1, 115, 26, SWP_NOZORDER);
    if (g_hRemoveBtn) SetWindowPos(g_hRemoveBtn, nullptr, rightX + 122, y1, 130, 26, SWP_NOZORDER);
    if (g_hClearBtn) SetWindowPos(g_hClearBtn, nullptr, rightX + 259, y1, 105, 26, SWP_NOZORDER);

    if (g_hOrderTypeLabel) SetWindowPos(g_hOrderTypeLabel, nullptr, rightX, y2 + 2, 42, 22, SWP_NOZORDER);
    if (g_hDineInRadio) SetWindowPos(g_hDineInRadio, nullptr, rightX + 44, y2 + 1, 75, 24, SWP_NOZORDER);
    if (g_hTakeOutRadio) SetWindowPos(g_hTakeOutRadio, nullptr, rightX + 122, y2 + 1, 85, 24, SWP_NOZORDER);

    if (g_hMethodLabel) SetWindowPos(g_hMethodLabel, nullptr, rightX + 215, y2 + 2, 55, 22, SWP_NOZORDER);
    if (g_hCashRadio) SetWindowPos(g_hCashRadio, nullptr, rightX + 272, y2 + 1, 62, 24, SWP_NOZORDER);
    if (g_hGCashRadio) SetWindowPos(g_hGCashRadio, nullptr, rightX + 336, y2 + 1, 70, 24, SWP_NOZORDER);

    if (g_hPaymentLabel) SetWindowPos(g_hPaymentLabel, nullptr, rightX, y3 + 2, 68, 22, SWP_NOZORDER);
    if (g_hPaymentEdit) SetWindowPos(g_hPaymentEdit, nullptr, rightX + 70, y3, 110, 26, SWP_NOZORDER);
    if (g_hCheckoutBtn) SetWindowPos(g_hCheckoutBtn, nullptr, rightX + 188, y3 - 1, 165, 28, SWP_NOZORDER);

    int btnW = (rightWidth - 25) / 6;
    if (btnW < 52) btnW = 52;
    if (btnW > 74) btnW = 74;
    int btnGap = 5;
    if (g_hCashExactBtn) SetWindowPos(g_hCashExactBtn, nullptr, rightX, y4, btnW, 26, SWP_NOZORDER);
    if (g_hCash50Btn) SetWindowPos(g_hCash50Btn, nullptr, rightX + (btnW + btnGap), y4, btnW, 26, SWP_NOZORDER);
    if (g_hCash100Btn) SetWindowPos(g_hCash100Btn, nullptr, rightX + (btnW + btnGap) * 2, y4, btnW, 26, SWP_NOZORDER);
    if (g_hCash200Btn) SetWindowPos(g_hCash200Btn, nullptr, rightX + (btnW + btnGap) * 3, y4, btnW, 26, SWP_NOZORDER);
    if (g_hCash500Btn) SetWindowPos(g_hCash500Btn, nullptr, rightX + (btnW + btnGap) * 4, y4, btnW, 26, SWP_NOZORDER);
    if (g_hCash1000Btn) SetWindowPos(g_hCash1000Btn, nullptr, rightX + (btnW + btnGap) * 5, y4, btnW, 26, SWP_NOZORDER);

    int y5 = y4 + 32;
    if (g_hChangeLabel) SetWindowPos(g_hChangeLabel, nullptr, rightX, y5, rightWidth, 22, SWP_NOZORDER);

    if (g_hStatusLabel) SetWindowPos(g_hStatusLabel, nullptr, leftMargin, H - 28, W - leftMargin - rightMargin, 22, SWP_NOZORDER);
}

static void ToggleFullscreen(HWND hwnd) {
    DWORD dwStyle = (DWORD)GetWindowLongPtr(hwnd, GWL_STYLE);
    if (!g_isFullscreen) {
        MONITORINFO mi = { sizeof(mi) };
        if (GetWindowPlacement(hwnd, &g_wpPrev) &&
            GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi)) {
            SetWindowLongPtr(hwnd, GWL_STYLE, (dwStyle & ~WS_OVERLAPPEDWINDOW) | WS_POPUP);
            SetWindowPos(hwnd, HWND_TOP,
                mi.rcMonitor.left, mi.rcMonitor.top,
                mi.rcMonitor.right - mi.rcMonitor.left,
                mi.rcMonitor.bottom - mi.rcMonitor.top,
                SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
            g_isFullscreen = true;
            if (g_hFullscreenBtn) {
                SetWindowTextW(g_hFullscreenBtn, L"Exit Fullscreen (F11)");
            }
        }
    } else {
        SetWindowLongPtr(hwnd, GWL_STYLE, (dwStyle & ~WS_POPUP) | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(hwnd, &g_wpPrev);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_isFullscreen = false;
        if (g_hFullscreenBtn) {
            SetWindowTextW(g_hFullscreenBtn, L"Fullscreen (F11)");
        }
    }
    RelayoutMainControls(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
}

static void CreateControls(HWND hwnd, HINSTANCE hInst) {
    g_hFontNormal = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_hFontBold = CreateFontW(-14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_hFontTotal = CreateFontW(-24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_hFontHuge = CreateFontW(-22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_hFontServing = CreateFontW(-26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    auto mkStatic = [&](const wchar_t* text, int x, int y, int w, int h, int id, HFONT font) {
        HWND h_ = CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE,
            x, y, w, h, hwnd, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)font, TRUE);
        return h_;
    };
    auto mkButton = [&](const wchar_t* text, int x, int y, int w, int h, int id, HFONT font = nullptr) {
        HWND h_ = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            x, y, w, h, hwnd, (HMENU)(INT_PTR)id, hInst, nullptr);
        SendMessageW(h_, WM_SETFONT, (WPARAM)(font ? font : g_hFontNormal), TRUE);
        return h_;
    };

    mkStatic(L"MANG DELFIN SIOMAI HOUSE - POS", 92, 15, 460, 26, 0, g_hFontBold);
    mkStatic(L"\"Authentic Siomai, Every Bite!\"", 92, 42, 400, 20, 0, g_hFontNormal);

    g_hInventoryBtn = mkButton(L"Inventory / Stocks", 660, 12, 145, 24, IDC_INVENTORY_BTN, g_hFontBold);
    g_hReceiptBtn = mkButton(L"Get Receipt", 815, 12, 145, 24, IDC_GET_RECEIPT_BTN, g_hFontBold);
    g_hWaitingBtn = mkButton(L"Waiting Queue", 660, 40, 145, 24, IDC_WAITING_BTN, g_hFontBold);
    g_hFullscreenBtn = mkButton(L"Fullscreen (F11)", 815, 40, 145, 24, IDC_FULLSCREEN_BTN, g_hFontBold);

    g_hMenuHeader = mkStatic(L"Menu:", 20, 72, 100, 18, 0, g_hFontBold);
    g_hMenuList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        20, 94, 430, 300, hwnd, (HMENU)(INT_PTR)IDC_MENU_LIST, hInst, nullptr);
    ListView_SetExtendedListViewStyle(g_hMenuList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    AddColumn(g_hMenuList, 0, L"Code", 45);
    AddColumn(g_hMenuList, 1, L"Item", 215);
    AddColumn(g_hMenuList, 2, L"Price", 80);
    AddColumn(g_hMenuList, 3, L"Stock", 70);
    SendMessageW(g_hMenuList, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    g_hQtyLabel = mkStatic(L"Qty:", 20, 404, 34, 24, IDC_QTY_LABEL, g_hFontNormal);
    g_hQtyMinusBtn = mkButton(L"-", 56, 401, 28, 26, IDC_QTY_MINUS, g_hFontBold);
    g_hQtyEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"1",
        WS_CHILD | WS_VISIBLE | ES_NUMBER | ES_CENTER, 86, 402, 46, 24,
        hwnd, (HMENU)(INT_PTR)IDC_QTY_EDIT, hInst, nullptr);
    SendMessageW(g_hQtyEdit, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    g_hQtyPlusBtn = mkButton(L"+", 134, 401, 28, 26, IDC_QTY_PLUS, g_hFontBold);
    g_hAddBtn = mkButton(L"Add to Order >>", 170, 401, 140, 26, IDC_ADD_BTN, g_hFontBold);
    g_hHistoryBtn = mkButton(L"Sales History...", 318, 401, 135, 26, IDC_HISTORY_BTN);

    g_hOrderHeader = mkStatic(L"Current Order:", 470, 72, 150, 18, 0, g_hFontBold);
    g_hOrderList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        470, 94, 400, 300, hwnd, (HMENU)(INT_PTR)IDC_ORDER_LIST, hInst, nullptr);
    ListView_SetExtendedListViewStyle(g_hOrderList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    AddColumn(g_hOrderList, 0, L"Item", 190);
    AddColumn(g_hOrderList, 1, L"Qty", 50);
    AddColumn(g_hOrderList, 2, L"Price", 75);
    AddColumn(g_hOrderList, 3, L"Amount", 80);
    SendMessageW(g_hOrderList, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);

    g_hEditOrderBtn = mkButton(L"Edit Selected", 470, 401, 115, 26, IDC_EDIT_ORDER_BTN);
    g_hRemoveBtn = mkButton(L"Remove Selected", 592, 401, 130, 26, IDC_REMOVE_BTN);
    g_hClearBtn = mkButton(L"Clear Order", 729, 401, 105, 26, IDC_CLEAR_BTN);

    g_hTotalLabel = mkStatic(L"Total: P0.00", 20, 445, 250, 30, IDC_TOTAL_LABEL, g_hFontTotal);
    g_hDiscountLabel = mkStatic(L"Discount: P0.00", 20, 477, 350, 22, IDC_DISCOUNT_LABEL, g_hFontBold);
    g_hDiscountTypeLabel = mkStatic(L"Discount:", 20, 510, 70, 24, 0, g_hFontNormal);
    g_hDiscountCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        92, 508, 165, 150, hwnd, (HMENU)(INT_PTR)IDC_DISCOUNT_COMBO, hInst, nullptr);
    SendMessageW(g_hDiscountCombo, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    const wchar_t* discounts[] = {L"No discount", L"Senior Citizen", L"PWD", L"Staff", L"Custom %"};
    const int percentages[] = {0, 20, 20, 10, 0};
    for (int i = 0; i < 5; ++i) {
        int index = (int)SendMessageW(g_hDiscountCombo, CB_ADDSTRING, 0, (LPARAM)discounts[i]);
        SendMessageW(g_hDiscountCombo, CB_SETITEMDATA, index, percentages[i]);
    }
    SendMessageW(g_hDiscountCombo, CB_SETCURSEL, 0, 0);
    g_hCustomDiscountEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_CENTER, 267, 508, 65, 26,
        hwnd, (HMENU)(INT_PTR)IDC_CUSTOM_DISCOUNT, hInst, nullptr);
    SendMessageW(g_hCustomDiscountEdit, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    g_hPercentLabel = mkStatic(L"%", 338, 510, 22, 22, 0, g_hFontNormal);
    UpdateDiscountInputState();

    g_hOrderTypeLabel = mkStatic(L"Type:", 470, 450, 42, 24, 0, g_hFontNormal);
    g_hDineInRadio = CreateWindowExW(0, L"BUTTON", L"Dine-In",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
        514, 449, 75, 24, hwnd, (HMENU)(INT_PTR)IDC_ORDER_DINEIN, hInst, nullptr);
    SendMessageW(g_hDineInRadio, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    g_hTakeOutRadio = CreateWindowExW(0, L"BUTTON", L"Take-Out",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
        592, 449, 85, 24, hwnd, (HMENU)(INT_PTR)IDC_ORDER_TAKEOUT, hInst, nullptr);
    SendMessageW(g_hTakeOutRadio, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    CheckRadioButton(hwnd, IDC_ORDER_DINEIN, IDC_ORDER_TAKEOUT, IDC_ORDER_DINEIN);

    g_hMethodLabel = mkStatic(L"Method:", 685, 450, 55, 24, 0, g_hFontNormal);
    g_hCashRadio = CreateWindowExW(0, L"BUTTON", L"Cash",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
        742, 449, 62, 24, hwnd, (HMENU)(INT_PTR)IDC_PAY_CASH, hInst, nullptr);
    SendMessageW(g_hCashRadio, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    g_hGCashRadio = CreateWindowExW(0, L"BUTTON", L"GCash",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
        806, 449, 70, 24, hwnd, (HMENU)(INT_PTR)IDC_PAY_GCASH, hInst, nullptr);
    SendMessageW(g_hGCashRadio, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    CheckRadioButton(hwnd, IDC_PAY_CASH, IDC_PAY_GCASH, IDC_PAY_CASH);

    g_hPaymentLabel = mkStatic(L"Payment:", 470, 482, 70, 24, IDC_PAYMENT_LABEL, g_hFontNormal);
    g_hPaymentEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE, 545, 480, 110, 26,
        hwnd, (HMENU)(INT_PTR)IDC_PAYMENT_EDIT, hInst, nullptr);
    SendMessageW(g_hPaymentEdit, WM_SETFONT, (WPARAM)g_hFontNormal, TRUE);
    g_hCheckoutBtn = mkButton(L"Complete Sale (F9)", 665, 479, 165, 28, IDC_CHECKOUT_BTN, g_hFontBold);
    g_hCashExactBtn = mkButton(L"Exact", 470, 510, 58, 26, IDC_CASH_EXACT);
    g_hCash50Btn = mkButton(L"P50", 533, 510, 58, 26, IDC_CASH_50);
    g_hCash100Btn = mkButton(L"P100", 596, 510, 58, 26, IDC_CASH_100);
    g_hCash200Btn = mkButton(L"P200", 659, 510, 58, 26, IDC_CASH_200);
    g_hCash500Btn = mkButton(L"P500", 722, 510, 58, 26, IDC_CASH_500);
    g_hCash1000Btn = mkButton(L"P1000", 785, 510, 58, 26, IDC_CASH_1000);
    g_hChangeLabel = mkStatic(L"Change: P0.00", 470, 542, 300, 22, IDC_CHANGE_LABEL, g_hFontBold);

    g_hStatusLabel = mkStatic(L"All rights reserved by Padura Paul",
                               20, 550, 850, 22, IDC_STATUS_LABEL, g_hFontNormal);

    PopulateMenuList();
    RelayoutMainControls(hwnd);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            InitNumbersFromLog();
            CreateControls(hwnd, ((LPCREATESTRUCT)lParam)->hInstance);
            SyncMenuStatusToSupabase();
            return 0;

        case WM_SIZE:
            RelayoutMainControls(hwnd);
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;

        case WM_GETMINMAXINFO: {
            LPMINMAXINFO mmi = (LPMINMAXINFO)lParam;
            mmi->ptMinTrackSize.x = 880;
            mmi->ptMinTrackSize.y = 580;
            return 0;
        }

        case WM_KEYDOWN:
            if (wParam == VK_F11) {
                ToggleFullscreen(hwnd);
                return 0;
            }
            if (wParam == VK_ESCAPE && g_isFullscreen) {
                ToggleFullscreen(hwnd);
                return 0;
            }
            break;

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int notification = HIWORD(wParam);
            if (id == IDC_ADD_BTN) AddSelectedItemToCart(hwnd);
            else if (id == IDC_EDIT_ORDER_BTN) EditSelectedCartItem(hwnd);
            else if (id == IDC_REMOVE_BTN) RemoveSelectedFromCart();
            else if (id == IDC_CLEAR_BTN) ClearCart();
            else if (id == IDC_CHECKOUT_BTN) DoCheckout(hwnd);
            else if (id == IDC_HISTORY_BTN) ShowHistoryWindow(hwnd);
            else if (id == IDC_QTY_MINUS) AdjustMainQty(-1);
            else if (id == IDC_QTY_PLUS) AdjustMainQty(+1);
            else if (id == IDC_INVENTORY_BTN) ShowInventoryWindow(hwnd);
            else if (id == IDC_GET_RECEIPT_BTN) ShowReceiptQrWindow(hwnd);
            else if (id == IDC_WAITING_BTN) ShowWaitingQueueWindow(hwnd);
            else if (id == IDC_FULLSCREEN_BTN) ToggleFullscreen(hwnd);
            else if (id == IDC_DISCOUNT_COMBO && notification == CBN_SELCHANGE) {
                UpdateDiscountInputState();
                UpdatePricingDisplay();
            } else if (id == IDC_CUSTOM_DISCOUNT && notification == EN_CHANGE) UpdatePricingDisplay();
            else if (id == IDC_PAYMENT_EDIT && notification == EN_CHANGE) UpdateLiveChangeDisplay();
            else if (id == IDC_CASH_EXACT) SetPaymentAmount(CurrentNetTotal());
            else if (id == IDC_CASH_50) SetPaymentAmount(50.0);
            else if (id == IDC_CASH_100) SetPaymentAmount(100.0);
            else if (id == IDC_CASH_200) SetPaymentAmount(200.0);
            else if (id == IDC_CASH_500) SetPaymentAmount(500.0);
            else if (id == IDC_CASH_1000) SetPaymentAmount(1000.0);
            else if (id == IDC_PAY_GCASH && notification == BN_CLICKED) {
                double net = CurrentNetTotal();
                if (net > 0.0) SetPaymentAmount(net);
            }
            return 0;
        }

        case WM_NOTIFY: {
            LPNMHDR nm = (LPNMHDR)lParam;
            if (nm->idFrom == IDC_MENU_LIST && nm->code == NM_DBLCLK) {
                OpenAddonsPopupForSelected(hwnd);
            } else if (nm->idFrom == IDC_ORDER_LIST && nm->code == NM_DBLCLK) {
                EditSelectedCartItem(hwnd);
            }
            return 0;
        }

        case WM_CTLCOLORSTATIC: {
            HWND ctrl = (HWND)lParam;
            HDC hdc = (HDC)wParam;
            if (ctrl == g_hStatusLabel) {
                bool isError = GetWindowLongPtr(g_hStatusLabel, GWLP_USERDATA) != 0;
                SetTextColor(hdc, isError ? RGB(180, 0, 0) : RGB(0, 110, 0));
            } else {
                SetTextColor(hdc, RGB(30, 30, 30));
            }
            SetBkMode(hdc, TRANSPARENT);
            static HBRUSH bg = CreateSolidBrush(RGB(250, 248, 245));
            return (LRESULT)bg;
        }

        case WM_ERASEBKGND: {
            HDC hdc = (HDC)wParam;
            RECT rc; GetClientRect(hwnd, &rc);
            HBRUSH brush = CreateSolidBrush(RGB(250, 248, 245));
            FillRect(hdc, &rc, brush);
            DeleteObject(brush);
            return 1;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (g_logoBitmap) {
                Graphics graphics(hdc);
                graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
                graphics.DrawImage(g_logoBitmap, 20, 8, 60, 60);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES | ICC_DATE_CLASSES | ICC_TAB_CLASSES };
    InitCommonControlsEx(&icc);

    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);
    g_logoBitmap = LoadLogoFromResource(hInstance);
    InitStock();

    const wchar_t* CLASS_NAME = L"MangDelfinPOSMainWnd";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(1));
    wc.hIconSm = wc.hIcon;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = CLASS_NAME;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"Mang Delfin Siomai House - POS",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 960, 680,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_KEYDOWN && GetActiveWindow() == hwnd) {
            if (msg.wParam == VK_F9) {
                DoCheckout(hwnd);
                continue;
            }
            if (msg.wParam == VK_F11) {
                ToggleFullscreen(hwnd);
                continue;
            }
            if (msg.wParam == VK_ESCAPE && g_isFullscreen) {
                ToggleFullscreen(hwnd);
                continue;
            }
            if (msg.wParam == VK_RETURN) {
                HWND focus = GetFocus();
                if (focus == g_hMenuList) {
                    OpenAddonsPopupForSelected(hwnd);
                    continue;
                }
                if (focus == g_hOrderList) {
                    EditSelectedCartItem(hwnd);
                    continue;
                }
                if (focus == g_hPaymentEdit) {
                    DoCheckout(hwnd);
                    continue;
                }
            }
            if (msg.wParam == VK_DELETE && GetFocus() == g_hOrderList) {
                RemoveSelectedFromCart();
                continue;
            }
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    delete g_logoBitmap;
    Gdiplus::GdiplusShutdown(gdiplusToken);
    return 0;
}
