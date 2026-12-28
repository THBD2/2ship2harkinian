# THB RC1 trên Windows UCRT64

Bản thử nghiệm dùng checkout 2Ship hiện tại. Mốc trước khi tách module là `e4aca91` trên nhánh `thb/rc1-cleanup`. Bản này cần ZAPDTR có thay đổi MinGW (commit cục bộ `866e1b8`). Repo chính vẫn trỏ về `ee3397a`, nên clone mới chưa tự lấy được bản ZAPDTR đã sửa. Giữ nguyên checkout ZAPDTR hiện có khi thử.

## Build

Dùng CMD ở thư mục gốc repo, Python 3.9 trở lên và bộ MSYS2 UCRT64 đã dùng để build RC1. Cần đủ GCC/G++, binutils, CMake, Ninja, pkgconf, SDL2, SDL2_net, zlib, bzip2, libzip, libpng, GLEW, GLFW, nlohmann-json, tinyxml2, spdlog, libogg, libvorbis, opus và opusfile.

```cmd
git -C ZAPDTR --no-pager log -1 --oneline
python tools\thb\build_windows.py
```

Có thể chỉ định vị trí MSYS2 và giới hạn số tác vụ nếu máy ít RAM. Thay đường dẫn dưới đây bằng thư mục thực tế.

```cmd
python tools\thb\build_windows.py --msys2 "C:\msys64" --jobs 2
```

Script ưu tiên `--msys2`, biến môi trường `THB_MSYS2`, UCRT64 trong PATH, cache CMake của checkout hiện tại, rồi thư mục msys64 trên ổ hệ thống. Script không cài gói, chuyển nhánh, cập nhật submodule hay áp lại patch RC1. CMake có thể cần mạng để lấy dependency.

Kết quả ở `..\build-thb-refactor\mm`. Lần đầu dùng thư mục mới, các lần sau dùng lại cache. Cấu hình Release vẫn tắt PCH. Hai bước chỉnh cờ linker Ninja từ bộ RC1 vẫn được giữ trong `ninja_compat.py`. Chúng chỉ sửa file sinh ra bên trong thư mục build thử. Script kiểm tra sự tồn tại của `2ship.exe` và `2ship.o2r`.

## Kiểm tra trong game

Dùng thư mục chạy riêng, giữ bản RC1 cũ và save gốc làm đối chứng. Chuẩn bị các DLL cần thiết và bản sao `mm.o2r` của bạn theo cách đã dùng với RC1. Script không sao chép game, mod, cấu hình hoặc save. Chép ba gói THB Text, UI và UI Extra vào thư mục `mods` của bản thử. Kiểm tra hội thoại có dấu, đặt tên, cảnh báo lưu ở tượng cú, credits và thoát game. Thử lại với thư mục mods trống để kiểm tra hội thoại gốc.

## Các phần đã tách

- `CMake/ThbMinGW.cmake` chứa thư viện âm thanh, SDL, GLFW, thư viện Windows và xử lý PCM GUID.
- `mm/2s2h/Localization/Vietnamese/TextResources.h` kiểm tra bảng hội thoại, credits và sự hiện diện của 108 glyph. Mã nạp bảng gốc vẫn quản lý bộ nhớ và trạng thái kích hoạt.
- Phần giải mã chữ, dữ liệu font, mã phím trong save và tài nguyên O2R giữ nguyên.
