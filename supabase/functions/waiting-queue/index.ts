import { createClient } from "https://esm.sh/@supabase/supabase-js@2";

const headers = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Headers": "apikey, authorization, content-type, x-pos-sync-key",
  "Access-Control-Allow-Methods": "GET, POST, PATCH, OPTIONS",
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
      .from("waiting_queue")
      .select("waiting_number,items_summary,status,created_at")
      .in("status", ["preparing", "ready"])
      .order("waiting_number");
    if (error)
      return new Response(JSON.stringify({ error: error.message }), { status: 500, headers });

    const all = data ?? [];
    return new Response(
      JSON.stringify({
        queue: all,
        preparing: all.filter((e) => e.status === "preparing"),
        ready: all.filter((e) => e.status === "ready"),
        updated_at: new Date().toISOString(),
      }),
      { headers },
    );
  }

  if (request.headers.get("x-pos-sync-key") !== Deno.env.get("POS_SYNC_KEY")) {
    return new Response(JSON.stringify({ error: "Unauthorized" }), { status: 401, headers });
  }

  if (request.method === "POST") {
    const body = await request.json();
    const waitingNumber = Number(body.waiting_number);
    if (!waitingNumber)
      return new Response(JSON.stringify({ error: "waiting_number required" }), {
        status: 400,
        headers,
      });

    const { error } = await supabase.from("waiting_queue").upsert(
      {
        waiting_number: waitingNumber,
        items_summary: String(body.items_summary ?? ""),
        status: String(body.status ?? "preparing"),
        created_at: new Date().toISOString(),
        updated_at: new Date().toISOString(),
      },
      { onConflict: "waiting_number" },
    );
    if (error)
      return new Response(JSON.stringify({ error: error.message }), { status: 500, headers });
    return new Response(JSON.stringify({ ok: true }), { headers });
  }

  if (request.method === "PATCH") {
    const body = await request.json();
    const waitingNumber = Number(body.waiting_number);
    const status = String(body.status ?? "");
    if (!waitingNumber || !status)
      return new Response(JSON.stringify({ error: "waiting_number and status required" }), {
        status: 400,
        headers,
      });

    const { error } = await supabase
      .from("waiting_queue")
      .update({ status, updated_at: new Date().toISOString() })
      .eq("waiting_number", waitingNumber);
    if (error)
      return new Response(JSON.stringify({ error: error.message }), { status: 500, headers });
    return new Response(JSON.stringify({ ok: true }), { headers });
  }

  return new Response(JSON.stringify({ error: "Method not allowed" }), { status: 405, headers });
});
