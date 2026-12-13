.PHONY: desktop web

desktop:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build --parallel
	./build/cube-architect

web:
	emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
	cmake --build build-web --parallel

web-run: web
	python3 -m http.server 8000 --directory build-web
