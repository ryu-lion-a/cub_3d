#!/usr/bin/env python3
import sys
from pypdf import PdfReader


def extract(pdf_path, out_path):
    reader = PdfReader(pdf_path)
    texts = []
    for i, page in enumerate(reader.pages):
        try:
            t = page.extract_text()
        except Exception:
            t = None
        if t:
            texts.append(t)
        else:
            # keep a placeholder so page numbers remain clear
            texts.append(f"[NO_TEXT_ON_PAGE_{i+1}]")
    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n\n".join(texts))


if __name__ == '__main__':
    if len(sys.argv) < 3:
        print("Usage: extract_pdf_text.py input.pdf output.txt")
        sys.exit(1)
    extract(sys.argv[1], sys.argv[2])
    print("DONE")
