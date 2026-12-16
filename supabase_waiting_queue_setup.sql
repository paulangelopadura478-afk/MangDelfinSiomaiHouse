-- ===================================================
-- Mang Delfin Siomai House - Waiting Queue Setup
-- Run this in your Supabase SQL Editor
-- ===================================================

CREATE TABLE IF NOT EXISTS waiting_queue (
    id SERIAL PRIMARY KEY,
    waiting_number INTEGER NOT NULL UNIQUE,
    items_summary TEXT DEFAULT '',
    status TEXT NOT NULL DEFAULT 'preparing', -- 'preparing', 'ready', 'served'
    created_at TIMESTAMPTZ DEFAULT now(),
    updated_at TIMESTAMPTZ DEFAULT now()
);

-- Enable RLS
ALTER TABLE waiting_queue ENABLE ROW LEVEL SECURITY;

-- Allow public read access for active queue items (website display)
CREATE POLICY "Public read active queue"
ON waiting_queue FOR SELECT
USING (status IN ('preparing', 'ready'));

-- Allow service role / authenticated POS access for updates
CREATE POLICY "Service full access on queue"
ON waiting_queue FOR ALL
TO service_role
USING (true)
WITH CHECK (true);
