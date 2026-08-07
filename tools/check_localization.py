#!/usr/bin/env python3
"""Validate the Korean runtime catalogues without building the game."""

from __future__ import annotations

from collections import Counter
from pathlib import Path
import re
import sys
import unicodedata


ROOT = Path(__file__).resolve().parents[1]
ENTRY_RE = re.compile(r"^[^#\s].*::.*$")
VARIABLE_RE = re.compile(r"\$\([A-Z0-9_]+\)")
FORMAT_RE = re.compile(
    r"%(?:[-+ #0]*\d*(?:\.\d+)?[diuoxXfFeEgGaAcsp]|[%<ESOProvV](?:[01])?)"
    r"|<[A-Za-z][A-Za-z -]*>"
)


def fail(message: str) -> None:
    print(f"localization error: {message}", file=sys.stderr)
    raise SystemExit(1)


def text_keys(path: Path) -> list[str]:
    return [
        line.strip()
        for line in path.read_text(encoding="utf-8").splitlines()
        if ENTRY_RE.match(line)
    ]


def narrative_entries(path: Path) -> dict[str, str]:
    entries: dict[str, list[str]] = {}
    current: str | None = None
    for line in path.read_text(encoding="utf-8").splitlines():
        if ENTRY_RE.match(line):
            current = line.strip()
            entries[current] = []
        elif current is not None:
            entries[current].append(line)
    return {key: "\n".join(lines) for key, lines in entries.items()}


def validate_narrative() -> None:
    english_path = ROOT / "text.txt"
    korean_path = ROOT / "text_ko.txt"
    english = english_path.read_text(encoding="utf-8")
    korean = korean_path.read_text(encoding="utf-8")

    if text_keys(english_path) != text_keys(korean_path):
        fail("text.txt and text_ko.txt entry keys or ordering differ")
    if Counter(VARIABLE_RE.findall(english)) != Counter(VARIABLE_RE.findall(korean)):
        fail("text_ko.txt changes a $(VARIABLE) placeholder")
    english_entries = narrative_entries(english_path)
    korean_entries = narrative_entries(korean_path)
    for key, english_entry in english_entries.items():
        if Counter(VARIABLE_RE.findall(english_entry)) != Counter(
            VARIABLE_RE.findall(korean_entries[key])
        ):
            fail(f"text_ko.txt changes a $(VARIABLE) placeholder in {key!r}")
    if "\ufffd" in korean:
        fail("text_ko.txt contains U+FFFD")
    if unicodedata.normalize("NFC", korean) != korean:
        fail("text_ko.txt is not NFC normalized")


def unescape(value: str) -> str:
    return (
        value.replace(r"\\", "\0")
        .replace(r"\n", "\n")
        .replace(r"\r", "\r")
        .replace(r"\t", "\t")
        .replace("\0", "\\")
    )


def validate_tsv() -> None:
    path = ROOT / "language_ko.tsv"
    if not path.exists():
        fail("language_ko.tsv is missing")
    seen: set[str] = set()
    for line_number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not raw or raw.startswith("#"):
            continue
        if raw.count("\t") != 1:
            fail(f"language_ko.tsv:{line_number} must contain exactly one tab")
        source_raw, translated_raw = raw.split("\t")
        source, translated = unescape(source_raw), unescape(translated_raw)
        if not source or not translated:
            fail(f"language_ko.tsv:{line_number} has an empty field")
        if source in seen:
            fail(f"language_ko.tsv:{line_number} duplicates {source!r}")
        seen.add(source)
        if Counter(FORMAT_RE.findall(source)) != Counter(FORMAT_RE.findall(translated)):
            fail(f"language_ko.tsv:{line_number} changes placeholders for {source!r}")
        if "\ufffd" in translated:
            fail(f"language_ko.tsv:{line_number} contains U+FFFD")
        if unicodedata.normalize("NFC", translated) != translated:
            fail(f"language_ko.tsv:{line_number} is not NFC normalized")


def validate_source_safety() -> None:
    unsafe_in_place = re.compile(
        r"\b([A-Za-z_][A-Za-z0-9_]*)\.strcpy\(\s*"
        r"language_text\(\s*\1\.buffer\(\)\s*\)\s*\)"
    )
    for path in (ROOT / "src").glob("*.cpp"):
        source = path.read_text(encoding="utf-8")
        match = unsafe_in_place.search(source)
        if match:
            line = source.count("\n", 0, match.start()) + 1
            fail(
                f"{path.relative_to(ROOT)}:{line} translates a BUF in place "
                "through a possibly aliased fallback pointer"
            )


def main() -> None:
    validate_narrative()
    validate_tsv()
    validate_source_safety()
    print(f"localization OK: {len(text_keys(ROOT / 'text_ko.txt'))} narrative entries")


if __name__ == "__main__":
    main()
