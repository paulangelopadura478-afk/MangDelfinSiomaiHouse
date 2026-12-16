create table if not exists public.receipts (
    id bigint generated always as identity primary key,
    receipt_code text not null unique,
    transaction_number integer not null,
    waiting_number integer,
    transaction_time text not null,
    payment_method text not null,
    subtotal numeric(10,2) not null,
    discount_name text not null default 'No discount',
    discount_percent numeric(5,2) not null default 0,
    discount_amount numeric(10,2) not null default 0,
    total_amount numeric(10,2),
    amount_paid numeric(10,2) not null,
    change_amount numeric(10,2) not null,
    items jsonb not null,
    created_at timestamptz not null default now()
);

alter table public.receipts add column if not exists waiting_number integer;
alter table public.receipts add column if not exists discount_name text not null default 'No discount';
alter table public.receipts add column if not exists discount_percent numeric(5,2) not null default 0;
alter table public.receipts add column if not exists discount_amount numeric(10,2) not null default 0;
alter table public.receipts add column if not exists total_amount numeric(10,2);

alter table public.receipts enable row level security;

drop policy if exists "anonymous_receipt_insert" on public.receipts;

create policy "anonymous_receipt_insert"
on public.receipts
for insert
to anon
with check (true);

insert into storage.buckets (id, name, public)
values ('receipt-pages', 'receipt-pages', true)
on conflict (id) do update set public = true;

drop policy if exists "public_receipt_page_read" on storage.objects;

create policy "public_receipt_page_read"
on storage.objects
for select
to public
using (bucket_id = 'receipt-pages');
