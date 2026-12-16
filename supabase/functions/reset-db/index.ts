import { createClient } from "https://esm.sh/@supabase/supabase-js@2";

const headers = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Headers": "apikey, authorization, content-type, x-pos-sync-key",
  "Content-Type": "application/json",
};

Deno.serve(async (request) => {
  if (request.method === "OPTIONS") return new Response("ok", { headers });
  if (request.method !== "POST") {
    return new Response(JSON.stringify({ error: "Method not allowed" }), { status: 405, headers });
  }

  const expectedKey = Deno.env.get("POS_SYNC_KEY") || "mdsh-live-menu-8f6d2c19";
  if (request.headers.get("x-pos-sync-key") !== expectedKey) {
    return new Response(JSON.stringify({ error: "Unauthorized" }), { status: 401, headers });
  }

  const supabase = createClient(
    Deno.env.get("SUPABASE_URL") ?? "",
    Deno.env.get("SUPABASE_SERVICE_ROLE_KEY") ?? "",
  );

  const { error: recErr } = await supabase.from("receipts").delete().gt("id", 0);
  if (recErr) {
    return new Response(JSON.stringify({ error: recErr.message }), { status: 500, headers });
  }

  const { error: waitErr } = await supabase.from("waiting_queue").delete().gt("id", 0);
  if (waitErr) {
    return new Response(JSON.stringify({ error: waitErr.message }), { status: 500, headers });
  }

  return new Response(JSON.stringify({ ok: true }), { headers });
});
