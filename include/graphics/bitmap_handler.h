//
// Created by telep on 12/17/2026.
//

#ifndef ENGINE3D_SDL__BITMAP_HANDLER_H
#define ENGINE3D_SDL__BITMAP_HANDLER_H
#include <string>
#include <cstdint>
class BitmapHandler {
private:
        uint32_t textureId = 0;
        int width = 0;
        int height = 0;
public:
        BitmapHandler() = default;
        ~BitmapHandler() {
                Unload();
        }
        BitmapHandler(const BitmapHandler&) = delete;
        BitmapHandler& operator=(const BitmapHandler&) = delete;
        BitmapHandler(BitmapHandler&& other) noexcept;
        BitmapHandler& operator=(BitmapHandler&& other) noexcept;
        bool LoadFromFile(const std::string& filepath, bool repeat = true, bool generateMipmaps = true);
        void Unload();
        uint32_t GetId() const;
        int GetWidth() const;
        int GetHeight() const;
        bool IsValid() const;





};
#endif //ENGINE3D_SDL__BITMAP_HANDLER_H