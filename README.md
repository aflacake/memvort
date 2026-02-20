# Memvort
Smart Notes

## Compile
Run from the `memvort/` folder:

```
g++ src/main.cpp src/App.cpp \
src/ui/MainWindow.cpp src/ui/Editor.cpp \
src/storage/FileStorage.cpp \
-lfltk -lole32 -luuid -lcomctl32 \
-o build/memvort.exe
```

So:

```
./build/memvort.exe
```