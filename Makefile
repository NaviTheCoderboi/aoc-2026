.PHONY: debug release clean

debug:
	meson setup build --native-file meson/debug.ini
	meson compile -C build

release:
	meson setup build-release --native-file meson/release.ini
	meson compile -C build-release

clean:
	rm -rf build build-release
