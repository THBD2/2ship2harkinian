# 2 Ship 2 Harkinian · Việt hóa THB

**RC1 · Windows x64 · MSYS2 UCRT64 · Khuyên dùng OpenGL**

Bản Việt hóa của THB cho *The Legend of Zelda: Majora’s Mask* trên [2 Ship 2 Harkinian](https://github.com/2ship2harkinian/2ship2harkinian). Bạn có thể đọc hội thoại và phần danh đề bằng tiếng Việt, đặt tên nhân vật có dấu và dùng giao diện Việt hóa khi chọn tệp, lưu game và thực hiện các hành động trong game.

**Nhánh `thb/refactor-01` chứa mã nguồn hỗ trợ tiếng Việt và công cụ build trên Windows.** Bạn cần chuẩn bị riêng dữ liệu game từ bản ROM của mình và [ba gói Việt hóa RC1](#ba-gói-việt-hóa). Lệnh build tạo `2ship.exe` và `2ship.o2r`. Lệnh này không tạo ba gói mod.

[Chạy bản THB đã build](#chạy-bản-thb-đã-build) · [Build từ mã nguồn](#build-từ-mã-nguồn) · [Xử lý sự cố](#xử-lý-sự-cố)

## Chạy bản THB đã build

1. Sao lưu save hiện có. Dùng thư mục riêng cho bản THB để thử nghiệm.
2. Đặt `2ship.exe`, `2ship.o2r` và thư mục `assets` từ cùng bản build vào thư mục chạy. Giữ nguyên các DLL đi kèm và `gamecontrollerdb.txt` nếu có.
3. Đặt bản sao `mm.o2r` tương thích cạnh `2ship.exe`. Nếu chưa có, dùng trình trích xuất của 2Ship với ROM được hỗ trợ của bạn theo [hướng dẫn gốc của 2Ship](https://github.com/2ship2harkinian/2ship2harkinian/tree/8a24047fbce8915993804e7819f4df4fa591551f#readme).
4. Tạo thư mục `mods` cạnh `2ship.exe` và chép trực tiếp ba tệp bên dưới vào đó.
5. Mở game, kiểm tra các gói THB trong menu **Mods**, bật **Alternate Assets** để hiện hình ảnh giao diện tiếng Việt, rồi thoát hẳn và mở lại game.

### Ba gói Việt hóa

| Tệp trong thư mục `mods` | Nội dung |
| --- | --- |
| `THB-MM-vi-Text.o2r` | Hội thoại, danh đề cuối game và 108 ký tự bổ sung cho phông chữ |
| `THB-MM-vi-UI.o2r` | 254 hình ảnh giao diện, gồm các nhãn hành động trong game |
| `THB-MM-vi-UI-Extra.o2r` | 11 hình ảnh bổ sung, gồm các nhãn tạo tệp và hộp thoại xác nhận lưu |

Để kiểm tra nhanh, hãy tạo một tệp mới, thử đặt tên **Đức**, rồi mở đoạn hội thoại đầu tiên. Nếu hội thoại có dấu nhưng các nút vẫn hiện tiếng Anh, hãy kiểm tra hai gói UI và tùy chọn **Alternate Assets**.

### Gõ tên tiếng Việt

Các nút dưới đây là nút N64 theo cấu hình điều khiển của bạn.

| Nút | Thao tác ở màn hình đặt tên |
| --- | --- |
| **R** | Chuyển giữa bảng chữ gốc và bảng chữ tiếng Việt |
| **L** | Đổi chữ thường và chữ hoa trên bảng tiếng Việt |
| **A** | Chọn ký tự hoặc xác nhận mục đang trỏ tới |
| **Start** | Đưa con trỏ đến nút kết thúc. Nhấn **A** để xác nhận |

Khi tên có ký tự mở rộng, Save Editor hiển thị `Extended name (read-only)` để tránh làm hỏng tên khi chỉnh sửa.

## Build từ mã nguồn

Cần Git, Python 3.9 trở lên và MSYS2 với môi trường **UCRT64**. Hướng dẫn này dùng Windows CMD cho các bước Git và Python.

### 1. Lấy mã nguồn và các submodule

Mở **CMD** trong thư mục dành cho dự án. Nên chọn thư mục chưa có bản build THB khác vì script tạo thư mục build bên cạnh thư mục mã nguồn.

```cmd
git clone --branch thb/refactor-01 --recurse-submodules https://github.com/THBD2/2ship2harkinian.git THB-2Ship
cd THB-2Ship
git submodule status --recursive
git -C ZAPDTR --no-pager log -1 --oneline
```

Kiểm tra commit của [ZAPDTR](https://github.com/THBD2/ZAPDTR/tree/thb/ucrt64-support) bắt đầu bằng `866e1b8`. Đây là bản có thay đổi để build bằng MinGW. Nếu đã clone đúng nhánh nhưng thiếu submodule, dùng hai lệnh dưới đây trong thư mục repo vừa clone.

```cmd
git submodule sync --recursive
git submodule update --init --recursive
```

### 2. Cài thư viện UCRT64

Mở **MSYS2 UCRT64**. Dán nguyên dòng sau vào cửa sổ đó. Cú pháp dấu ngoặc nhọn dùng cho Bash của MSYS2.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,binutils,cmake,ninja,pkgconf,SDL2,SDL2_net,zlib,bzip2,libzip,libpng,glew,glfw,nlohmann-json,tinyxml2,spdlog,libogg,libvorbis,opus,opusfile}
```

### 3. Biên dịch

Quay lại cửa sổ **CMD** đang ở thư mục `THB-2Ship` để chạy script build.

```cmd
python tools\thb\build_windows.py
```

Có thể chỉ định thư mục MSYS2 và giới hạn số tác vụ chạy song song. Lệnh dưới đây dùng hai tác vụ để giảm lượng RAM cần khi build.

```cmd
python tools\thb\build_windows.py --msys2 "C:\msys64" --jobs 2
```

Khi thấy `BUILD OK`, dùng Explorer để mở thư mục kết quả.

```cmd
explorer "..\build-thb-refactor\mm"
```

Tiếp tục theo [hướng dẫn chạy game](#chạy-bản-thb-đã-build). Xem [BUILD-THB.md](BUILD-THB.md) để biết cách script chọn bộ công cụ, cấu hình CMake và xử lý liên kết trên MinGW.

Nếu Windows báo thiếu DLL khi chạy bản vừa build, mở CMD trong thư mục chứa `2ship.exe` và thêm thư mục `bin` của UCRT64 vào PATH cho phiên này. Sửa đường dẫn cho khớp với bản MSYS2 đã dùng để build.

```cmd
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
2ship.exe
```

## Xử lý sự cố

| Hiện tượng | Cách kiểm tra |
| --- | --- |
| `Extractor assets not found` | Kiểm tra thư mục `assets` nằm cạnh `2ship.exe` và có dữ liệu trích xuất của 2Ship. Game vẫn kiểm tra thư mục này khi đã có `mm.o2r`. |
| Cả hội thoại và giao diện đều là tiếng Anh | Kiểm tra đúng bản `2ship.exe` của THB, đúng thư mục `mods` của bản đang chạy và đủ ba tệp O2R. Bật các mod rồi khởi động lại. |
| Giao diện đã đổi nhưng hội thoại chưa đổi | Kiểm tra gói Text. Nếu thiếu một trong 108 ký tự của bộ phông, engine sẽ dùng hội thoại gốc. |
| Game thoát khi dùng DirectX 11 | Đã gặp lỗi này khi thử RC1 trên Windows. Chọn OpenGL trong phần cài đặt đồ họa nếu vào được menu. |
| `Missing UCRT64 tools` | Kiểm tra các gói ở bước 2 và truyền `--msys2` trỏ tới thư mục cài đặt MSYS2. |
| `Build directory belongs to another checkout` | Thư mục build đang thuộc bản mã nguồn khác. Clone vào một thư mục cha riêng để giữ nguyên bản cũ. |

### Kiểm tra nhật ký

Để ghi nhật ký, mở CMD tại thư mục chứa `2ship.exe`. Chạy dòng đầu, đợi đến màn hình chính rồi thoát game. Chạy dòng thứ hai để lọc các thông báo của THB.

```cmd
2ship.exe > thb-runtime.log 2>&1
findstr /L /C:"[THB]" thb-runtime.log
```

Khi nạp đủ phần văn bản của RC1, nhật ký sẽ có hai dòng sau.

```text
[THB] Dialogue 4587/4587
[THB] Credits 45/45
```

Hai số đếm cho biết số mục văn bản đã khớp với dữ liệu game. Hãy kiểm tra riêng giao diện trong game. Nếu gặp dòng `[THB] Rejected`, gửi kèm dòng đó khi báo lỗi.

## Đóng góp và ghi công

Khi báo lỗi, vui lòng ghi phiên bản Windows, OpenGL hay DirectX 11, commit đang dùng (`git rev-parse --short HEAD`) và các bước để tái hiện. Với lỗi dịch, ảnh chụp đoạn hội thoại cùng tên nhân vật và địa điểm sẽ giúp tìm đúng câu. Vui lòng bỏ thông tin cá nhân khỏi nhật ký và không đính kèm ROM hoặc dữ liệu game.

- **THB** — Việt hóa và tích hợp hỗ trợ tiếng Việt vào 2Ship.
- [2 Ship 2 Harkinian](https://github.com/2ship2harkinian/2ship2harkinian) — dự án gốc và cộng đồng phát triển bản PC.
- [HarbourMasters/ZAPDTR](https://github.com/HarbourMasters/ZAPDTR) — công cụ xử lý tài nguyên gốc.
