#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#ifdef _WIN32
#include <windows.h>
void EnableANSIColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
void GetConsoleSize(int& cols, int& rows) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}
#endif

const std::string ASCII_CHARS = " .:-=+*#%@";

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <path_to_image>\n";
        return 1;
    }

#ifdef _WIN32
    EnableANSIColors();
#endif

    int width, height, channels;
    unsigned char* data = stbi_load(argv[1], &width, &height, &channels, 3);
    if (!data) return 1;

    // Бесконечный цикл полезен, если вы захотите менять размер окна на лету
    // Но для начала сделаем один проход
    int consoleWidth, consoleHeight;
    GetConsoleSize(consoleWidth, consoleHeight);

    // --- РАСТЯГИВАНИЕ ВО ВЕСЬ ЭКРАН ---
    // Вычисляем размеры выходной матрицы символов
    int outWidth = consoleWidth / 2; // По 2 символа на пиксель
    int outHeight = consoleHeight - 1; // -1 строка для каретки/сообщений

    for (int y = 0; y < outHeight; y++) {
        for (int x = 0; x < outWidth; x++) {
            // Масштабируем координаты пикселя (Stretch mode)
            // Мы берем координаты в процентах от выходного окна и проецируем на оригинал
            int srcX = (int)((float)x / outWidth * width);
            int srcY = (int)((float)y / outHeight * height);

            // Защита от выхода за границы
            if (srcX >= width) srcX = width - 1;
            if (srcY >= height) srcY = height - 1;

            int index = (srcY * width + srcX) * 3;
            int r = data[index];
            int g = data[index + 1];
            int b = data[index + 2];

            int brightness = (int)(0.299 * r + 0.587 * g + 0.114 * b);
            int charIndex = brightness * (int)(ASCII_CHARS.length() - 1) / 255;
            char c = ASCII_CHARS[charIndex];

            printf("\033[38;2;%d;%d;%dm%c%c", r, g, b, c, c);
        }
        printf("\033[0m\n"); // Сброс цвета и перенос строки
    }

    stbi_image_free(data);

    // Перемещаем курсор в начало, чтобы "Done" не портило картинку (опционально)
    printf("\n\033[1;32mRender complete! Fullscreen mode.\033[0m");

    std::cin.get();
    return 0;
}