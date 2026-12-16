import { createClient } from "https://esm.sh/@supabase/supabase-js@2";

const headers = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Headers": "apikey, authorization, content-type, x-pos-sync-key",
  "Content-Type": "application/json",
};

Deno.serve(async (request) => {
  if (request.method === "OPTIONS") return new Response("ok", { headers });
  const supabase = createClient(
    Deno.env.get("SUPABASE_URL") ?? "",
    Deno.env.get("SUPABASE_SERVICE_ROLE_KEY") ?? "",
  );

  if (request.method === "GET") {
    const { data, error } = await supabase
      .from("menu_status")
      .select("menu_code,available,stock_text,updated_at")
      .order("menu_code");
    if (error) return new Response(JSON.stringify({ error: error.message }), { status: 500, headers });
    return new Response(JSON.stringify({ menu: data ?? [] }), { headers });
  }

  if (request.method !== "POST") return new Response(JSON.stringify({ error: "Method not allowed" }), { status: 405, headers });
  if (request.headers.get("x-pos-sync-key") !== Deno.env.get("POS_SYNC_KEY")) {
    return new Response(JSON.stringify({ error: "Unauthorized" }), { status: 401, headers });
  }

  const body = await request.json();
  const menu = Array.isArray(body.menu) ? body.menu : [];
  const rows = menu.map((item: { code: number; name: string; available: boolean; stock_text: string }) => ({
    menu_code: Number(item.code),
    item_name: String(item.name ?? ""),
    available: Boolean(item.available),
    stock_text: String(item.stock_text ?? ""),
    updated_at: new Date().toISOString(),
  })).filter((item: { menu_code: number }) => Number.isInteger(item.menu_code) && item.menu_code > 0);
  if (!rows.length) return new Response(JSON.stringify({ error: "No menu data provided" }), { status: 400, headers });

  const { error } = await supabase.from("menu_status").upsert(rows, { onConflict: "menu_code" });
  if (error) return new Response(JSON.stringify({ error: error.message }), { status: 500, headers });
  return new Response(JSON.stringify({ ok: true, count: rows.length }), { headers });
});
