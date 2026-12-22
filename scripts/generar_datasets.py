#!/usr/bin/env python3
"""
generar_datasets_ue.py

Script de preprocesamiento reproducible para la actividad de grafos (AED).
Lee el dataset fuente de SimpleMaps (`worldcities.csv`), filtra las ciudades
de los 27 paises de la Union Europea (UE-27), limpia duplicados conocidos
(como The Hague como capital secundaria de NL y municipios con poblacion
metropolitana repetida en la misma conurbacion) y exporta los 4 ficheros CSV
listos para el programa en C++ (`grafos_aed.cpp`):

  - dataset/ue_27_capitales.csv
  - dataset/ue_top_100.csv
  - dataset/ue_top_500.csv
  - dataset/ue_top_1000.csv
"""

import csv
import math
from pathlib import Path

UE_27 = {
    "AT", "BE", "BG", "CY", "CZ", "DE", "DK", "EE", "ES", "FI", "FR", "GR",
    "HR", "HU", "IE", "IT", "LT", "LU", "LV", "MT", "NL", "PL", "PT", "RO",
    "SE", "SI", "SK",
}

RUTA_ENTRADA = Path("dataset/raw/worldcities.csv")
DIR_SALIDA = Path("dataset/simplemaps")
COLUMNAS_SALIDA = ["ciudad", "pais", "lat", "lng", "poblacion"]


def haversine_km(lat1: float, lon1: float, lat2: float, lon2: float) -> float:
    """Calcula la distancia ortodromica en kilometros entre dos coordenadas."""
    r = 6371.0
    p1, p2 = math.radians(lat1), math.radians(lat2)
    dp = math.radians(lat2 - lat1)
    dl = math.radians(lon2 - lon1)
    a = math.sin(dp / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(dl / 2) ** 2
    return 2 * r * math.asin(math.sqrt(a))


def cargar_ciudades_ue(ruta_csv: Path) -> tuple[list[dict], list[dict]]:
    """Carga y filtra las ciudades de la UE-27 y sus capitales primarias."""
    ciudades = []
    capitales = []

    with ruta_csv.open(encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f):
            iso2 = row.get("iso2", "").strip()
            if iso2 not in UE_27:
                continue

            raw_pop = row.get("population", "").strip()
            poblacion = int(float(raw_pop)) if raw_pop else 0

            registro = {
                "ciudad": row["city_ascii"].strip(),
                "pais": iso2,
                "lat": float(row["lat"]),
                "lng": float(row["lng"]),
                "poblacion": poblacion,
            }
            ciudades.append(registro)

            if row.get("capital", "").strip() == "primary":
                capitales.append(registro)

    return ciudades, capitales


def deduplicar_capitales(capitales: list[dict]) -> list[dict]:
    """Conserva exactamente una capital por pais (la de mayor poblacion)."""
    capitales_ordenadas = sorted(capitales, key=lambda x: x["poblacion"], reverse=True)
    vistos = set()
    resultado = []

    for c in capitales_ordenadas:
        if c["pais"] not in vistos:
            vistos.add(c["pais"])
            resultado.append(c)

    return resultado


def filtrar_duplicados_metro(filas: list[dict], radio_km: float = 25.0) -> list[dict]:
    """
    Elimina entradas duplicadas dentro de una misma area metropolitana
    (mismo pais, misma poblacion exacta y distancia menor a `radio_km`),
    como ocurre con varios municipios de Silesia/Katowice en SimpleMaps.
    """
    ordenadas = sorted(filas, key=lambda x: x["poblacion"], reverse=True)
    resultado = []

    for c in ordenadas:
        es_duplicado = any(
            c["pais"] == r["pais"]
            and c["poblacion"] == r["poblacion"]
            and haversine_km(c["lat"], c["lng"], r["lat"], r["lng"]) < radio_km
            for r in resultado
        )
        if not es_duplicado:
            resultado.append(c)

    return resultado


def guardar_csv(ruta: Path, filas: list[dict]) -> None:
    """Exporta la lista de ciudades a un CSV limpio."""
    with ruta.open("w", encoding="utf-8", newline="") as out:
        writer = csv.DictWriter(out, fieldnames=COLUMNAS_SALIDA)
        writer.writeheader()
        writer.writerows(filas)
    print(f"Generado: {ruta} ({len(filas)} filas)")


def main() -> None:
    if not RUTA_ENTRADA.exists():
        raise FileNotFoundError(
            f"No se encontro '{RUTA_ENTRADA}'. Coloca ahi el worldcities.csv de SimpleMaps."
        )

    DIR_SALIDA.mkdir(parents=True, exist_ok=True)

    ciudades_ue, capitales_raw = cargar_ciudades_ue(RUTA_ENTRADA)
    capitales = deduplicar_capitales(capitales_raw)
    ciudades_limpias = filtrar_duplicados_metro(ciudades_ue, radio_km=25.0)

    guardar_csv(DIR_SALIDA / "ue_27_capitales.csv", capitales)
    guardar_csv(DIR_SALIDA / "ue_top_100.csv", ciudades_limpias[:100])
    guardar_csv(DIR_SALIDA / "ue_top_500.csv", ciudades_limpias[:500])
    guardar_csv(DIR_SALIDA / "ue_top_1000.csv", ciudades_limpias[:1000])

    print(
        f"Resumen: {len(ciudades_ue)} ciudades UE leidas -> "
        f"{len(ciudades_limpias)} tras deduplicacion metropolitana."
    )


if __name__ == "__main__":
    main()
