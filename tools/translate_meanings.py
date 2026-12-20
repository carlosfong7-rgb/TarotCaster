#!/usr/bin/env python3
import json
import os
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

API_URL = "https://api.groq.com/openai/v1/chat/completions"
MODEL = "openai/gpt-oss-120b"


def main():
    api_key = os.environ.get("GROQ_API_KEY")
    if not api_key:
        print("Falta la variable de entorno GROQ_API_KEY. Configúrala con tu clave nueva de Groq.")
        return 1

    base = Path(__file__).resolve().parent.parent
    source = base / "resources" / "card_meanings.json"
    duplicate = base / "card_meanings.json"
    data = json.loads(source.read_text(encoding="utf-8"))

    for index, card in enumerate(data["tarot_interpretations"], 1):
        part = {key: card[key] for key in ("fortune_telling", "keywords", "meanings") if key in card}
        prompt = (
            "Traduce al español mexicano neutro estos significados de tarot. "
            "Responde EXCLUSIVAMENTE con un objeto JSON válido con las mismas claves "
            "y la misma estructura, sin texto adicional ni bloques de código.\n\n"
            + json.dumps(part, ensure_ascii=False)
        )
        body = json.dumps({
            "model": MODEL,
            "messages": [{"role": "user", "content": prompt}],
            "temperature": 0.3,
        }).encode()

        translated = None
        for attempt in range(5):
            try:
                request = urllib.request.Request(
                    API_URL,
                    data=body,
                    headers={
                        "Authorization": "Bearer " + api_key,
                        "Content-Type": "application/json",
                        "User-Agent": "TarotCaster-Translator/1.0",
                    },
                )
                with urllib.request.urlopen(request, timeout=60) as response:
                    result = json.load(response)
                text = result["choices"][0]["message"]["content"].strip()
                start = text.find("{")
                end = text.rfind("}") + 1
                candidate = json.loads(text[start:end])
                if "meanings" in candidate and "keywords" in candidate:
                    translated = candidate
                    break
            except urllib.error.HTTPError as error:
                if error.code == 429:
                    print(f"Carta {index}/78: límite de velocidad, espera 60 segundos...")
                    time.sleep(60)
                else:
                    print(f"Carta {index}/78: error HTTP {error.code}, reintento...")
                    time.sleep(5)
            except Exception as error:
                print(f"Carta {index}/78: reintento ({error})")
                time.sleep(5)

        if translated is None:
            print(f"Carta {index}/78: se conserva en inglés")
            continue

        card.update(translated)
        output = {"description": data["description"], "tarot_interpretations": data["tarot_interpretations"]}
        for path in (source, duplicate):
            path.write_text(json.dumps(output, ensure_ascii=False, indent=4) + "\n", encoding="utf-8")
        print(f"Carta {index}/78: traducida")
        time.sleep(1)

    print("Listo: los significados de las cartas están en español mexicano.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
