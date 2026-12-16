-- ==============================================================================
-- Mang Delfin Siomai House — One-Click Database Fix
-- Fixes: Receipts, Waiting Queue, and Online Menu Stock Status
-- RUN THIS IN YOUR SUPABASE SQL EDITOR (https://supabase.com/dashboard)
-- ==============================================================================

-- ------------------------------------------------------------------------------
-- 1. FIX RECEIPTS TABLE (Add missing columns for Discounts and Waiting Numbers)
-- ------------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS public.receipts (
    id bigint generated always as identity primary key,
    receipt_code text not null unique,
    transaction_number integer not null,
    transaction_time text not null,
    payment_method text not null,
    subtotal numeric(10,2) not null,
    amount_paid numeric(10,2) not null,
    change_amount numeric(10,2) not null,
    items jsonb not null,
    created_at timestamptz not null default now()
);

ALTER TABLE public.receipts ADD COLUMN IF NOT EXISTS waiting_number integer;
ALTER TABLE public.receipts ADD COLUMN IF NOT EXISTS discount_name text not null default 'No discount';
ALTER TABLE public.receipts ADD COLUMN IF NOT EXISTS discount_percent numeric(5,2) not null default 0;
ALTER TABLE public.receipts ADD COLUMN IF NOT EXISTS discount_amount numeric(10,2) not null default 0;
ALTER TABLE public.receipts ADD COLUMN IF NOT EXISTS total_amount numeric(10,2);

ALTER TABLE public.receipts ENABLE ROW LEVEL SECURITY;

DROP POLICY IF EXISTS "anonymous_receipt_insert" ON public.receipts;
CREATE POLICY "anonymous_receipt_insert"
ON public.receipts FOR INSERT
TO anon
WITH CHECK (true);

DROP POLICY IF EXISTS "public_receipt_select" ON public.receipts;
CREATE POLICY "public_receipt_select"
ON public.receipts FOR SELECT
TO public
USING (true);


-- ------------------------------------------------------------------------------
-- 2. FIX WAITING QUEUE TABLE (For POS desktop app & website live queue)
-- ------------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS public.waiting_queue (
    id bigint generated always as identity primary key,
    waiting_number integer not null unique,
    items_summary text default '',
    status text not null default 'preparing', -- 'preparing', 'ready', 'served'
    created_at timestamptz not null default now(),
    updated_at timestamptz not null default now()
);

ALTER TABLE public.waiting_queue ENABLE ROW LEVEL SECURITY;

-- Allow website to view live queue
DROP POLICY IF EXISTS "public_waiting_queue_select" ON public.waiting_queue;
CREATE POLICY "public_waiting_queue_select"
ON public.waiting_queue FOR SELECT
TO public
USING (true);

-- Allow POS desktop app (anon role) to insert, update, and manage the queue
DROP POLICY IF EXISTS "anon_waiting_queue_all" ON public.waiting_queue;
CREATE POLICY "anon_waiting_queue_all"
ON public.waiting_queue FOR ALL
TO anon
USING (true)
WITH CHECK (true);


-- ------------------------------------------------------------------------------
-- 3. FIX MENU STATUS TABLE (For real-time stock/availability on website)
-- ------------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS public.menu_status (
    menu_code integer primary key,
    item_name text not null,
    available boolean not null default true,
    stock_text text not null default '0',
    updated_at timestamptz not null default now()
);

ALTER TABLE public.menu_status ENABLE ROW LEVEL SECURITY;

-- Allow website to view live menu availability
DROP POLICY IF EXISTS "public_menu_status_select" ON public.menu_status;
CREATE POLICY "public_menu_status_select"
ON public.menu_status FOR SELECT
TO public
USING (true);

-- Allow POS desktop app (anon role) to upsert menu stock levels
DROP POLICY IF EXISTS "anon_menu_status_all" ON public.menu_status;
CREATE POLICY "anon_menu_status_all"
ON public.menu_status FOR ALL
TO anon
USING (true)
WITH CHECK (true);

-- Reload PostgREST schema cache
NOTIFY pgrst, 'reload schema';
