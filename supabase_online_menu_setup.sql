create table if not exists public.menu_status (
    menu_code integer primary key,
    item_name text not null,
    available boolean not null default false,
    stock_text text not null default '0',
    updated_at timestamptz not null default now()
);

alter table public.menu_status enable row level security;

drop policy if exists "public_menu_status_read" on public.menu_status;

create policy "public_menu_status_read"
on public.menu_status
for select
to anon, authenticated
using (true);
