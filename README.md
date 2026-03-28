# AIM-app

## Dependencies

- Allegro lib on Linux
  https://github.com/liballeg/allegro_wiki/wiki/Quickstart
- FFTW lib on Unix
  http://www.fftw.org/fftw3_doc/Installation-on-Unix.html

```bash
wget -r ftp://ftp.fftw.org/pub/fftw/fftw-3.3.10.tar.gz -O fftw.tar.gz
tar -xzvf fftw.tar.gz
cd fftw-3.3.10
./configure
make
make install
```

## Run

```bash
make
./main
```
