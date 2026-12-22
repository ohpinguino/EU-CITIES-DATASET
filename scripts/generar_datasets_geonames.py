#!/usr/bin/env python3
"""

Lee dataset/raw/cities15000.txt (GeoNames, separado por tabuladores),
filtra TODAS las ciudades europeas (timezone 'Europe/*' + Chipre) usando
poblaciones municipales reales y exporta los 4 CSV compatibles con grafos_aed.cpp:

  - dataset/europa_capitales.csv
  - dataset/europa_top_100.csv
  - dataset/europa_top_500.csv
  - dataset/europa_top_1000.csv

"""

import csv
from pathlib import Path

RUTA_ENTRADA = Path("dataset/raw/cities15000.txt")
DIR_SALIDA = Path("dataset/geoname")
COLUMNAS_SALIDA = ["ciudad", "pais", "lat", "lng", "poblacion"]


def cargar_geonames_europa(ruta_txt: Path) -> tuple[list[dict], list[dict]]:
    ciudades = []
    capitales = []

    with ruta_txt.open(encoding="utf-8") as f:
        for linea in f:
            cols = linea.rstrip("\n").split("\t")
            if len(cols) < 18:
                continue

            iso2 = cols[8].strip()
            timezone = cols[17].strip()

            # Filtrar todas las ciudades cuya zona horaria pertenezca a Europa (y Chipre si aplica)
            if not (timezone.startswith("Europe/") or iso2 == "CY"):
                continue

            nombre = cols[2].strip() or cols[1].strip()  # asciiname, fallback a name
            lat = float(cols[4])
            lng = float(cols[5])
            feature_code = cols[7].strip()
            poblacion = int(cols[14]) if cols[14].strip().isdigit() else 0

            registro = {
                "ciudad": nombre,
                "pais": iso2,
                "lat": lat,
                "lng": lng,
                "poblacion": poblacion,
            }
            ciudades.append(registro)

            if feature_code == "PPLC":
                capitales.append(registro)

    return ciudades, capitales


def deduplicar_por_pais(filas: list[dict]) -> list[dict]:
    ordenadas = sorted(filas, key=lambda x: x["poblacion"], reverse=True)
    vistos = set()
    resultado = []
    for c in ordenadas:
        if c["pais"] not in vistos:
            vistos.add(c["pais"])
            resultado.append(c)
    return resultado


def guardar_csv(ruta: Path, filas: list[dict]) -> None:
    with ruta.open("w", encoding="utf-8", newline="") as out:
        writer = csv.DictWriter(out, fieldnames=COLUMNAS_SALIDA)
        writer.writeheader()
        writer.writerows(filas)
    print(f"Generado: {ruta} ({len(filas)} filas)")


def main() -> None:
    if not RUTA_ENTRADA.exists():
        raise FileNotFoundError(
            f"No se encontro '{RUTA_ENTRADA}'. Coloca ahi el cities15000.txt de GeoNames."
        )

    DIR_SALIDA.mkdir(parents=True, exist_ok=True)
    ciudades_eu, capitales_raw = cargar_geonames_europa(RUTA_ENTRADA)

    capitales = deduplicar_por_pais(capitales_raw)
    ciudades_ordenadas = sorted(ciudades_eu, key=lambda x: x["poblacion"], reverse=True)

    guardar_csv(DIR_SALIDA / "europa_capitales.csv", capitales)
    guardar_csv(DIR_SALIDA / "europa_top_100.csv", ciudades_ordenadas[:100])
    guardar_csv(DIR_SALIDA / "europa_top_500.csv", ciudades_ordenadas[:500])
    guardar_csv(DIR_SALIDA / "europa_top_1000.csv", ciudades_ordenadas[:1000])

    print(
        f"Total ciudades europeas leidas: {len(ciudades_eu)} | "
        f"Capitales unicas: {len(capitales)}"
    )


if __name__ == "__main__":
    main()
