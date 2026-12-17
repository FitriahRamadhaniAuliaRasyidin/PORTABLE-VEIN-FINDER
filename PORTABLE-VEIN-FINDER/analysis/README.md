# Analisis citra RAW dan CLAHE

Skrip `clahe_analysis.py` memproses citra grayscale/RGB di direktori `data/raw/<jarak>/`, menerapkan CLAHE, lalu menghitung rerata intensitas dan simpangan baku intensitas sebagai indeks kontras global. Nilai `delta` adalah selisih indeks kontras CLAHE dan RAW.

Contoh:

```bash
pip install -r analysis/requirements.txt
python analysis/clahe_analysis.py --input data/raw --output data/processed --clip-limit 2.0 --tile-grid-size 8
```

**Penting:** `clipLimit=2.0` dan `tileGridSize=8` adalah nilai default awal pada skrip ini, bukan parameter yang dipastikan sama dengan notebook Google Colab pada laporan. Untuk mereproduksi angka laporan, samakan parameter CLAHE, cara konversi grayscale, area citra, resolusi, dan rumus metrik dengan notebook asli.
