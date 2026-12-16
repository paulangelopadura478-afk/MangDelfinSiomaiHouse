# Mang Delfin Siomai House — POS (Windows GUI version)

A native Windows desktop app — plain Win32 API + Common Controls, with
GDI+ used only to draw the logo. No browser, no Electron, no
Qt/wxWidgets runtime to install. Just one `.exe` that starts instantly.

## Just want to use it?

`MangDelfinPOS.exe` is already built with your logo and icon baked in
— double-click it and go. Windows SmartScreen may warn you the first
time since it's unsigned; click "More info" → "Run anyway."

## What's new in this version

- **Mode of payment** — choose **Cash** or **GCash** with radio buttons
  next to the payment box. It's saved with every transaction, shown on
  the receipt, and recorded in the log and Sales History.
- **Inventory / Stocks** — a new button in the header (top-right, next
  to the logo/title) opens a separate window with two tabs:
  - **Today's Stock** — see how many of each item you have left.
    Items at 10 or fewer are flagged **LOW - reorder soon**. Selling
    items automatically deducts from stock; select an item, enter a
    quantity, and click **Restock Selected Item** when new stock comes
    in.
  - **Order Ingredients** — first choose a menu item, then pick from
    only that item's recipe ingredients. For example, selecting either
    Gulaman Drink size shows its gulaman ingredients only. Set the
    quantity, an optional note, and **Place Order** — every order is
    listed with its date/time and saved permanently to
    `stock_orders_log.txt`, separate from the sales log.

- **Trimmed menu** — Squid Ball, Kikiam, and Fishball removed.
- **Siomai Rice Meal** is now **P50.00**.
- **Gulaman Drink** added in two sizes to choose from: **Small (P5)**
  and **Large (P10)** — shown as two separate menu rows.
- **+ / − quantity buttons** next to the Qty box on the main window.
- **Click-to-add popup**: double-click any menu item and a small
  window pops up with the item name, price, and big **−** / **+**
  buttons to set the quantity, then **Add to Order**.
- **Your logo** is now the app's window/taskbar icon *and* is shown
  in the header of the main window.
- **Sales History** now has a **date picker** — pick any date from the
  calendar dropdown and it shows just that day's sales as a receipt:
  **Order 1**, **Order 2**, etc., each with its items, payment, and
  change, plus a total for the day.

## How it works

- **Menu** (left list) — every siomai-house item with its price.
  - Double-click an item to open the quantity popup (− / + / Add to
    Order), **or**
  - Select it, adjust **Qty** with the **−** / **+** buttons (or type
    a number), then click **Add to Order >>**.
- **Current Order** (right list) shows everything added, with a
  running **Total** below it.
- **Remove Selected** takes one line out of the order; **Clear Order**
  empties it completely.
- Enter the customer's cash in **Payment**, click **Complete Sale** —
  it checks the payment is enough, shows a receipt popup with the
  correct **Change**, and logs the sale.
- **Sales History...** opens a window with a date picker at the top
  (defaults to the most recent sale's date). Pick any date to see that
  day's sales laid out like a receipt — **Order 1**, **Order 2**, and
  so on — each with its items, payment, change, and a day total.

Every completed sale is appended to `transactions_log.txt`, and every
stock order is appended to `stock_orders_log.txt` — both created next
to the `.exe` the first time you use each feature, so records are kept
permanently, not just for the current run.

## QR receipt for customer phones

After a completed sale, click **Get Receipt** to show a QR code for the
customer. The customer scans it with their phone camera to open their
receipt as a PDF. Every completed sale also creates a
`receipt_qr_*.png` image and saves the receipt record to Supabase.

Before using it, open the Supabase SQL Editor and run
`supabase_receipts_setup.sql`. Then deploy the included receipt function
from the project folder:
```
supabase functions deploy receipt --no-verify-jwt
```
The function source is in `supabase/functions/receipt/index.ts`. The
Supabase URL and anon key are in `src/supabase_config.h`; use only an
anon key in this desktop app, never a service-role key.

## Rebuilding it yourself

`src/main.cpp` is included if you want to change the menu, prices,
colors, or layout. `app.manifest` and `app.rc` give the app its modern
control styling, DPI awareness, window icon, and embedded logo — keep
`app.manifest`, `app.rc`, and the `assets/` folder (`app.ico`,
`logo.png`) alongside `main.cpp` when rebuilding.

### Option A — MinGW-w64 with QR receipts (g++)
From this folder:
```
windres app.rc -O coff -o app.res
g++ -std=c++17 -O2 -municode -mwindows -IC:/msys64/ucrt64/include/opencv4 -o MangDelfinPOS.exe src/main.cpp app.res -lcomctl32 -lgdiplus -lole32 -lwinhttp -lopencv_objdetect -lopencv_imgcodecs -lopencv_imgproc -lopencv_core
```

### Option B — MSVC (Visual Studio "Desktop development with C++")
From the **Developer Command Prompt for VS**, in this folder:
```
rc app.rc
cl /EHsc /std:c++17 src\main.cpp app.res /Fe:MangDelfinPOS.exe /link comctl32.lib gdiplus.lib ole32.lib user32.lib gdi32.lib /SUBSYSTEM:WINDOWS
```

## Customizing recipes

Open `src/main.cpp` and edit the `g_recipes` list near the top to
add, remove, or rename the ingredients shown for each menu item:
```cpp
static const std::vector<Recipe> g_recipes = {
    {1, {L"Ground Pork (kg)", L"Garlic (kg)"}},
};
```

## Customizing the menu

Open `src/main.cpp` and edit the `g_menu` list near the top:
```cpp
static std::vector<MenuItem> g_menu = {
    {1, L"Pork Siomai (per piece)", 10.00},
    // add more items here...
};
```
Each entry is `{code, name, price}` — the code must stay unique.

## Replacing the logo/icon

Drop a new square image in as `assets/logo.png` (used for the header
picture) and regenerate `assets/app.ico` from it (any icon-maker tool,
or Pillow: `Image.open(...).save('app.ico', sizes=[(16,16),(32,32),(48,48),(256,256)])`),
then rebuild.

## Files
```
MangDelfinPOS_GUI/
├── MangDelfinPOS.exe      # Ready-to-run Windows app (built for you)
├── src/
│   └── main.cpp            # Full source code
├── assets/
│   ├── app.ico               # Window / taskbar icon (from your logo)
│   └── logo.png               # Logo shown in the app header
├── app.manifest                # Modern styling / DPI-awareness manifest
├── app.rc                       # Resource script (manifest, icon, logo)
└── README.md                      # This file
```

---
Made for **Mang Delfin Siomai House** — "Authentic Siomai, Every Bite!"
