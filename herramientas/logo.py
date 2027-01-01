"""Pasa arte/logo_gris.png y arte/logo_rojo.png a trama de 1 bit y escribe logo.blood."""
from pathlib import Path
from PIL import Image

RAIZ = Path(__file__).resolve().parent.parent
BAYER = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5]


def trama(nombre, ancho, tope):
    im = Image.open(RAIZ / "arte" / nombre).convert("L")
    alto = round(im.height * ancho / im.width)
    media = im.resize((ancho, alto), Image.BOX).load()
    cubre = im.point(lambda v: 255 if v else 0).resize((ancho, alto), Image.BOX).load()
    filas = []
    for y in range(alto):
        fila = []
        for x in range(ancho):
            c = cubre[x, y] / 255
            # Solo los puntos cubiertos al menos a medias; así el borde queda limpio.
            tono = media[x, y] / 255 / c / tope if c >= 0.5 else 0
            fila.append(tono > (BAYER[y % 4 * 4 + x % 4] + 0.5) / 16)
        filas.append(fila)
    return filas


def palabras(filas):
    out = []
    for f in filas:
        for i in range(0, len(f), 64):
            out.append(sum(1 << k for k, v in enumerate(f[i:i + 64]) if v))
    return out


def main():
    lineas = ["/// Logotipo en 1 bit. Archivo generado por herramientas/logo.py a partir de arte/: no se edita a mano.", "namespace bnd.logo", ""]
    for nombre, ancho in (("BIG", 400), ("SMALL", 230)):
        gris, rojo = trama("logo_gris.png", ancho, 0.9), trama("logo_rojo.png", ancho, 1.0)
        lineas.append(f"pub const {nombre}_W: u64 = {ancho}\npub const {nombre}_H: u64 = {len(gris)}")
        for capa, filas in (("INK", gris), ("RED", rojo)):
            d = palabras(filas)
            lineas.append(f"const {nombre}_{capa}: [u64; {len(d)}] = [")
            for i in range(0, len(d), 8):
                lineas.append("    " + ", ".join(f"{v:#x}" for v in d[i:i + 8]) + ",")
            lineas.append("]")
        lineas.append("")
    lineas.append("""fn stamp(mut px: [u32], bits: [u64], w: u64, h: u64, x: i64, y: i64, color: u32) {
    let row = (w + 63) / 64
    for j in 0..h {
        for i in 0..w {
            if (bits[j * row + i / 64] >> (i % 64)) & 1 == 1 { bnd.render.put(mut px, x + i.to_i64(), y + j.to_i64(), color) }
        }
    }
}

pub fn draw(mut px: [u32], big: bool, x: i64, y: i64) {
    if big {
        stamp(mut px, BIG_INK, BIG_W, BIG_H, x, y, bnd.render.INK)
        stamp(mut px, BIG_RED, BIG_W, BIG_H, x, y, bnd.render.RED)
    } else {
        stamp(mut px, SMALL_INK, SMALL_W, SMALL_H, x, y, bnd.render.INK)
        stamp(mut px, SMALL_RED, SMALL_W, SMALL_H, x, y, bnd.render.RED)
    }
}
""")
    (RAIZ / "logo.blood").write_text("\n".join(lineas), encoding="utf8", newline="\n")


main()
