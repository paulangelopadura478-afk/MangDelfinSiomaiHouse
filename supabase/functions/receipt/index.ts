import { createClient } from "https://esm.sh/@supabase/supabase-js@2";

const pdfEscape = (value: unknown) =>
  String(value ?? "")
    .replace(/[^\x20-\x7E]/g, "")
    .replaceAll("\\", "\\\\")
    .replaceAll("(", "\\(")
    .replaceAll(")", "\\)");

const charWidth = (ch: string, bold: boolean): number => {
  if ("iIl.,:;!'|".includes(ch)) return bold ? 0.28 : 0.25;
  if ("fjrt()-/ ".includes(ch)) return bold ? 0.34 : 0.31;
  if ("mwMW@%".includes(ch)) return bold ? 0.86 : 0.80;
  if (ch >= "A" && ch <= "Z") return bold ? 0.68 : 0.64;
  if (ch >= "0" && ch <= "9") return 0.56;
  return bold ? 0.56 : 0.52;
};

const textWidth = (str: string, size: number, bold = false): number => {
  let w = 0;
  for (const ch of str) w += charWidth(ch, bold);
  return w * size;
};

interface ReceiptPdfData {
  receipt_code: string;
  transaction_number: number | string;
  waiting_number?: number | null;
  transaction_time: string;
  payment_method: string;
  subtotal: number;
  discount_name?: string;
  discount_percent?: number;
  discount_amount?: number;
  total_amount?: number;
  amount_paid: number;
  change_amount: number;
  items: Array<{ name: string; quantity: number; unit_price: number }>;
}

const makeReceiptPdf = (data: ReceiptPdfData): Uint8Array => {
  const W = 360;
  const pad = 22;
  const innerW = W - pad * 2;
  const items = data.items ?? [];

  const subtotal = Number(data.subtotal ?? data.total_amount ?? 0);
  const discountAmt = Number(data.discount_amount ?? 0);
  const total = Number(data.total_amount ?? subtotal - discountAmt);
  const paid = Number(data.amount_paid ?? total);
  const change = Number(data.change_amount ?? Math.max(0, paid - total));
  const hasWaiting = Boolean(data.waiting_number);
  const hasDiscount = discountAmt > 0;

  const metaH = hasWaiting ? 76 : 60;
  const itemsH = Math.max(1, items.length) * 20 + 26;
  const totalsH = 98 + (hasDiscount ? 16 : 0);
  const H = 20 + 74 + 14 + metaH + 14 + itemsH + 10 + totalsH + 46;

  const ops: string[] = [];

  const fillRect = (x: number, yBottom: number, w: number, h: number, r: number, g: number, b: number) => {
    ops.push(`${r.toFixed(3)} ${g.toFixed(3)} ${b.toFixed(3)} rg ${x.toFixed(2)} ${yBottom.toFixed(2)} ${w.toFixed(2)} ${h.toFixed(2)} re f`);
  };

  const strokeRect = (x: number, yBottom: number, w: number, h: number, r: number, g: number, b: number, lw = 0.8) => {
    ops.push(`${lw} w ${r.toFixed(3)} ${g.toFixed(3)} ${b.toFixed(3)} RG ${x.toFixed(2)} ${yBottom.toFixed(2)} ${w.toFixed(2)} ${h.toFixed(2)} re S`);
  };

  const drawLine = (x1: number, y1: number, x2: number, y2: number, r: number, g: number, b: number, lw = 0.7, dashed = false) => {
    ops.push(`${lw} w ${dashed ? "[3 3] 0 d" : "[] 0 d"} ${r.toFixed(3)} ${g.toFixed(3)} ${b.toFixed(3)} RG ${x1.toFixed(2)} ${y1.toFixed(2)} m ${x2.toFixed(2)} ${y2.toFixed(2)} l S [] 0 d`);
  };

  const drawText = (str: string, x: number, y: number, size: number, bold: boolean, r: number, g: number, b: number) => {
    const font = bold ? "/F2" : "/F1";
    ops.push(`BT ${font} ${size} Tf ${r.toFixed(3)} ${g.toFixed(3)} ${b.toFixed(3)} rg ${x.toFixed(2)} ${y.toFixed(2)} Td (${pdfEscape(str)}) Tj ET`);
  };

  const drawCentered = (str: string, y: number, size: number, bold: boolean, r: number, g: number, b: number) => {
    const clean = pdfEscape(str);
    const w = textWidth(clean, size, bold);
    drawText(str, (W - w) / 2, y, size, bold, r, g, b);
  };

  const drawRight = (str: string, rightX: number, y: number, size: number, bold: boolean, r: number, g: number, b: number) => {
    const clean = pdfEscape(str);
    const w = textWidth(clean, size, bold);
    drawText(str, rightX - w, y, size, bold, r, g, b);
  };

  fillRect(0, 0, W, H, 1, 1, 1);

  const headerH = 74;
  const headerBottom = H - 20 - headerH;
  fillRect(pad, headerBottom, innerW, headerH, 0.545, 0.094, 0.180);
  fillRect(pad, headerBottom, innerW, 3.5, 0.851, 0.467, 0.024);

  drawCentered("MANG DELFIN SIOMAI HOUSE", headerBottom + 44, 13.5, true, 1, 1, 1);
  drawCentered("OFFICIAL DIGITAL RECEIPT", headerBottom + 27, 8.5, true, 0.992, 0.902, 0.541);
  drawCentered("Antipolo City, Rizal  |  Fresh Steamed Daily", headerBottom + 13, 7.5, false, 0.95, 0.88, 0.88);

  let y = headerBottom - 14;
  const metaBottom = y - metaH;
  fillRect(pad, metaBottom, innerW, metaH, 0.980, 0.965, 0.941);
  strokeRect(pad, metaBottom, innerW, metaH, 0.906, 0.867, 0.824, 0.8);

  let my = y - 16;
  if (hasWaiting) {
    drawText(`Waiting Number: #${data.waiting_number}`, pad + 12, my, 10.5, true, 0.545, 0.094, 0.180);
    drawRight(`Txn #${data.transaction_number}`, W - pad - 12, my, 9.5, true, 0.122, 0.094, 0.086);
    my -= 16;
  } else {
    drawText(`Transaction #${data.transaction_number}`, pad + 12, my, 9.5, true, 0.122, 0.094, 0.086);
    my -= 16;
  }
  drawText(`Date: ${data.transaction_time}`, pad + 12, my, 8.2, false, 0.431, 0.357, 0.333);
  drawRight(`Method: ${data.payment_method || "Cash"}`, W - pad - 12, my, 8.2, true, 0.122, 0.094, 0.086);
  my -= 15;
  drawText(`ID: ${data.receipt_code}`, pad + 12, my, 7.4, false, 0.545, 0.094, 0.180);

  y = metaBottom - 20;
  drawText("ITEM", pad + 2, y, 8, true, 0.431, 0.357, 0.333);
  drawRight("AMOUNT", W - pad - 2, y, 8, true, 0.431, 0.357, 0.333);
  y -= 6;
  drawLine(pad, y, W - pad, y, 0.812, 0.710, 0.639, 0.9, false);
  y -= 16;

  if (items.length === 0) {
    drawText("Verified Order Items", pad + 2, y, 9, false, 0.431, 0.357, 0.333);
    y -= 20;
  } else {
    for (const item of items) {
      let label = `${item.quantity} x ${item.name}`;
      if (label.length > 38) label = label.slice(0, 35) + "...";
      const amt = `PHP ${(item.quantity * item.unit_price).toFixed(2)}`;
      drawText(label, pad + 2, y, 9, false, 0.122, 0.094, 0.086);
      drawRight(amt, W - pad - 2, y, 9, true, 0.122, 0.094, 0.086);
      y -= 6;
      drawLine(pad, y, W - pad, y, 0.92, 0.89, 0.86, 0.5, true);
      y -= 14;
    }
  }

  y -= 2;
  drawLine(pad, y, W - pad, y, 0.812, 0.710, 0.639, 0.8, false);
  y -= 16;

  drawText("Subtotal", pad + 2, y, 9, false, 0.431, 0.357, 0.333);
  drawRight(`PHP ${subtotal.toFixed(2)}`, W - pad - 2, y, 9, false, 0.122, 0.094, 0.086);
  y -= 16;

  if (hasDiscount) {
    const dLabel = `Discount (${data.discount_name || "Promo"} ${Number(data.discount_percent ?? 0).toFixed(0)}%)`;
    drawText(dLabel, pad + 2, y, 9, false, 0.020, 0.588, 0.412);
    drawRight(`-PHP ${discountAmt.toFixed(2)}`, W - pad - 2, y, 9, true, 0.020, 0.588, 0.412);
    y -= 16;
  }

  const totalBoxH = 26;
  const totalBoxBottom = y - 16;
  fillRect(pad, totalBoxBottom, innerW, totalBoxH, 1.0, 0.945, 0.953);
  strokeRect(pad, totalBoxBottom, innerW, totalBoxH, 0.95, 0.78, 0.81, 0.7);
  drawText("TOTAL AMOUNT", pad + 10, totalBoxBottom + 8, 10.5, true, 0.545, 0.094, 0.180);
  drawRight(`PHP ${total.toFixed(2)}`, W - pad - 10, totalBoxBottom + 8, 11.5, true, 0.545, 0.094, 0.180);

  y = totalBoxBottom - 16;
  drawText("Amount Paid", pad + 2, y, 9, false, 0.431, 0.357, 0.333);
  drawRight(`PHP ${paid.toFixed(2)}`, W - pad - 2, y, 9, true, 0.122, 0.094, 0.086);
  y -= 15;
  drawText("Change", pad + 2, y, 9, false, 0.431, 0.357, 0.333);
  drawRight(`PHP ${change.toFixed(2)}`, W - pad - 2, y, 9, true, 0.122, 0.094, 0.086);

  y -= 16;
  drawLine(pad, y, W - pad, y, 0.85, 0.80, 0.76, 0.7, true);
  y -= 16;
  drawCentered("Salamat po! Balik ka ulit!", y, 9.5, true, 0.545, 0.094, 0.180);
  y -= 12;
  drawCentered("Verified via Mang Delfin POS", y, 7.5, false, 0.612, 0.537, 0.510);

  const content = ops.join("\n");
  const objects = [
    "<< /Type /Catalog /Pages 2 0 R >>",
    "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
    `<< /Type /Page /Parent 2 0 R /MediaBox [0 0 ${W} ${H}] /Resources << /Font << /F1 5 0 R /F2 6 0 R >> >> /Contents 4 0 R >>`,
    `<< /Length ${new TextEncoder().encode(content).length} >>\nstream\n${content}\nendstream`,
    "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>",
    "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold >>",
  ];
  let pdf = "%PDF-1.4\n";
  const offsets = [0];
  objects.forEach((object) => {
    offsets.push(new TextEncoder().encode(pdf).length);
    pdf += `${offsets.length - 1} 0 obj\n${object}\nendobj\n`;
  });
  const xref = new TextEncoder().encode(pdf).length;
  pdf += `xref\n0 ${objects.length + 1}\n0000000000 65535 f \n`;
  offsets.slice(1).forEach((offset) => {
    pdf += `${String(offset).padStart(10, "0")} 00000 n \n`;
  });
  pdf += `trailer\n<< /Size ${objects.length + 1} /Root 1 0 R >>\nstartxref\n${xref}\n%%EOF`;
  return new TextEncoder().encode(pdf);
};

Deno.serve(async (request) => {
  const requestUrl = new URL(request.url);
  const code = requestUrl.searchParams.get("code") ?? "";
  const download = requestUrl.searchParams.get("download") === "1";
  if (!/^MDSH-[0-9a-f-]+$/i.test(code)) {
    return new Response("Invalid receipt code.", { status: 400 });
  }

  const supabase = createClient(
    Deno.env.get("SUPABASE_URL") ?? "",
    Deno.env.get("SUPABASE_SERVICE_ROLE_KEY") ?? "",
  );
  const { data, error } = await supabase
    .from("receipts")
    .select("receipt_code,transaction_number,waiting_number,transaction_time,payment_method,subtotal,discount_name,discount_percent,discount_amount,total_amount,amount_paid,change_amount,items")
    .eq("receipt_code", code)
    .maybeSingle();

  if (error || !data) {
    return new Response("Receipt not found.", { status: 404 });
  }

  return new Response(makeReceiptPdf(data as ReceiptPdfData), {
    headers: {
      "Content-Type": "application/pdf",
      "Content-Disposition": `${download ? "attachment" : "inline"}; filename="receipt-${data.transaction_number}.pdf"`,
      "Cache-Control": "no-store",
    },
  });
});
