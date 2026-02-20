#pragma once
#include <iostream>
#include <easyX.h>
#include "Camera.h"

#pragma comment(lib,"MSIMG32.LIB")

inline void putimage_alpha(int x, int y, IMAGE* img, BYTE alpha = 255) {
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(NULL), x, y, w, h,
		GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER,0,alpha,AC_SRC_ALPHA }
	);
}

inline void putimage_alpha(const Camera& camera, int x, int y, IMAGE* img, BYTE alpha = 255) {
	int w = img->getwidth();
	int h = img->getheight();
	const Vector2& pos_camera = camera.getPos();
	AlphaBlend(GetImageHDC(NULL), static_cast<int>(x - pos_camera.x), static_cast<int>(y - pos_camera.y), w, h,
		GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER,0,alpha,AC_SRC_ALPHA }
	);
}