# ♻️ EcoSmart Bin
### Hệ thống thùng rác thông minh tích hợp AI và IoT

**Lĩnh vực:** Hệ thống nhúng | Trí tuệ nhân tạo | Internet vạn vật | Tự động hóa

---

## 1. Giới thiệu dự án

**EcoSmart Bin** là dự án xây dựng mô hình thùng rác thông minh, tích hợp hệ thống nhúng, cảm biến, trí tuệ nhân tạo (AI) và công nghệ Internet vạn vật (IoT).

Dự án hướng đến tự động hóa quá trình phân loại rác, giám sát mức độ đầy của các ngăn chứa theo thời gian thực và hỗ trợ tối ưu hóa hoạt động thu gom rác thải.

Hệ thống dự kiến phân loại rác thành ba nhóm chính:

- Kim loại.
- Nhựa.
- Giấy và các loại rác khác.

## 2. Mục tiêu dự án

- Thiết kế mô hình thùng rác thông minh có cơ cấu phân loại rác tự động gồm 3 ngăn.
- Phát hiện người dùng đến gần và tự động mở nắp thùng rác.
- Nhận diện rác kim loại bằng cảm biến tiệm cận.
- Ứng dụng AI và xử lý ảnh để nhận diện các loại rác không phải kim loại.
- Giám sát mức độ đầy của từng ngăn chứa bằng cảm biến.
- Truyền dữ liệu giám sát thông qua giao thức MQTT.
- Xây dựng Dashboard hiển thị trạng thái hoạt động và mức độ đầy của thùng rác.
- Gửi cảnh báo qua Telegram khi một trong các ngăn chứa vượt ngưỡng 80%.
- Mô phỏng vị trí các thùng rác và đề xuất thứ tự ưu tiên thu gom.

## 3. Kiến trúc hệ thống

Hệ thống được chia thành các khối chức năng chính:

| Khối chức năng | Nhiệm vụ |
|---|---|
| Điều khiển nhúng | Đọc dữ liệu cảm biến và điều khiển cơ cấu chấp hành |
| Nhận diện AI | Phân loại rác thông qua xử lý hình ảnh |
| Phần cứng | Cảm biến, động cơ và cơ cấu cơ khí |
| Truyền thông MQTT | Trao đổi dữ liệu giữa các khối hệ thống |
| Dashboard | Giám sát mức độ đầy và trạng thái hoạt động |
| Telegram Bot | Gửi cảnh báo khi thùng rác gần đầy |
| Bản đồ thu gom | Hiển thị vị trí và hỗ trợ xác định thứ tự thu gom |

## 4. Nguyên lý hoạt động

1. **Phát hiện người dùng:** Cảm biến khoảng cách phát hiện người đến gần và kích hoạt cơ cấu mở nắp tự động.
2. **Nhận diện kim loại:** Cảm biến tiệm cận kiểm tra vật thể có chứa kim loại hay không.
3. **Phân loại bằng AI:** Nếu không phải kim loại, camera chụp ảnh và mô hình AI tiến hành nhận diện loại rác.
4. **Điều khiển phân loại:** Bộ điều khiển gửi lệnh đến động cơ Servo hoặc Stepper để đưa rác vào ngăn phù hợp.
5. **Giám sát mức đầy:** Cảm biến siêu âm đo khoảng cách từ cảm biến đến bề mặt rác trong từng ngăn.
6. **Truyền dữ liệu:** Thông tin loại rác, thời gian xử lý và mức độ đầy được gửi đến MQTT Broker dưới định dạng JSON.
7. **Giám sát trực tuyến:** Dashboard hiển thị dữ liệu và trạng thái hoạt động của hệ thống.
8. **Cảnh báo:** Telegram Bot tự động gửi thông báo khi mức độ đầy của một ngăn vượt 80%.
9. **Hỗ trợ thu gom:** Bản đồ hiển thị vị trí các thùng rác và hỗ trợ đề xuất thứ tự ưu tiên thu gom.

## 5. Công nghệ và linh kiện sử dụng

| Công nghệ / Linh kiện | Chức năng |
|---|---|
| ESP8266 / ESP32 / STM32 | Điều khiển hệ thống nhúng |
| Cảm biến siêu âm | Đo mức độ đầy của thùng rác |
| Cảm biến tiệm cận | Phát hiện kim loại |
| Camera | Thu thập hình ảnh rác |
| AI / Computer Vision | Nhận diện và phân loại rác |
| Servo / Stepper Motor | Điều khiển nắp và cơ cấu phân loại |
| MQTT | Truyền thông IoT |
| JSON | Định dạng dữ liệu trao đổi |
| Telegram Bot API | Gửi thông báo và cảnh báo |
| Công nghệ Web | Xây dựng Dashboard giám sát |

*Lưu ý: Danh sách bộ điều khiển và linh kiện sẽ được cập nhật theo cấu hình phần cứng thực tế của nhóm.*

## 6. Cấu trúc thư mục dự án

```text
EcoSmartBin/
│
├── AI/                 # Mô hình AI và nhận diện hình ảnh
├── dashboard/          # Giao diện giám sát hệ thống
├── firmware/           # Chương trình điều khiển nhúng
├── hardware/           # Sơ đồ mạch và tài liệu phần cứng
├── images/             # Hình ảnh mô hình và quá trình thực hiện
├── mqtt/               # Cấu hình và truyền thông MQTT
├── telegram/           # Chương trình Telegram Bot
├── tests/              # Kiểm thử và đánh giá hệ thống
├── docs/               # Báo cáo và tài liệu kỹ thuật
├── simulation/         # Mô phỏng hệ thống và tuyến thu gom
│
├── README.md
└── .gitignore
```

## 7. Các chỉ tiêu kỹ thuật dự kiến

Các thông số dưới đây là mục tiêu thiết kế trong đề xuất dự án, chưa phải kết quả thực nghiệm đã được xác nhận.

| Chỉ tiêu | Mục tiêu |
|---|---|
| Thời gian xử lý một vật rác | Không quá 3 giây |
| Độ chính xác nhận diện kim loại | 100% |
| Độ chính xác phân loại bằng AI | 85–90% |
| Sai số đo mức độ đầy | Dưới 2 cm |
| Ngưỡng cảnh báo Telegram | Trên 80% |
| Khả năng xử lý mất Wi-Fi | Khôi phục dữ liệu, hạn chế mất dữ liệu |

## 8. Kế hoạch phát triển

- [ ] Hoàn thiện kiến trúc hệ thống và thiết kế phần cứng.
- [ ] Lập trình điều khiển cảm biến và cơ cấu chấp hành.
- [ ] Xây dựng mô hình AI nhận diện và phân loại rác.
- [ ] Triển khai giao tiếp UART giữa bộ xử lý AI và vi điều khiển.
- [ ] Cấu hình MQTT và truyền dữ liệu.
- [ ] Xây dựng Dashboard giám sát.
- [ ] Phát triển Telegram Bot cảnh báo.
- [ ] Tích hợp và kiểm thử toàn bộ hệ thống.
- [ ] Đánh giá kết quả và hoàn thiện báo cáo.

## 9. Trạng thái dự án

**Trạng thái:** Đang phát triển.

Đây là dự án cuối kỳ của nhóm sinh viên. Các chức năng và thông số kỹ thuật sẽ được cập nhật theo tiến độ triển khai, tích hợp và kiểm thử thực tế.

## 10. Thông tin nhóm thực hiện

- **Trường:** Trường Đại học Công nghệ – Đại học Quốc gia Hà Nội.
- **Khoa:** Điện tử – Viễn thông.
- **Học phần:** ELT3244_1.
- **Nhóm:** 15.

**Thành viên:**
- Nguyễn Phúc Tiến.
- Nguyễn Văn Phương.
- Phan Đình Phương Nam.

---

*EcoSmart Bin – Hướng tới giải pháp quản lý rác thải thông minh và bền vững.*