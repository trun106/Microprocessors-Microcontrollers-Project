# Microprocessors-Microcontrollers-Project
The implementation of a traffic light system for a two-road intersection on the XNUCLEO-F103RB board (STM32F103RB chip)

## Clone repo về:
```bash
git clone https://github.com/trun106/Microprocessors-Microcontrollers-Project.git
```

hoặc nếu xài ssh:
```bash
git clone git@github.com:trun106/Microprocessors-Microcontrollers-Project.git
```

## Phân việc:
- 1 ng quản github + làm số 4
- 1 ng làm số 2
- 1 ng làm số 1 + 3
- report viết chung

| NO | Phần Việc | Loài Người |
| -------- | -------- | -------- |
| 1 | Scheduler: all functions complete, SCH_Update is O(1), one-shot tasks supported| Unidentified |
| 2 | State machine design; sensible and safe transitions between modes| Unidentified |
| 3 | Traffic light functions: automatic, manual, timing adjustment | Unidentified |
| 4 | Supporting modules: software timer, button, DHT20, LCD | Trung |
| 5 | Code organization: hardware/software layer separation, naming conventions, commit history | Trung |
| 6 | Report and demo | Toàn bộ |

## Lưu ý:
* Clone về và nhớ **tạo branch** ghi tên giống như phần việc được giao, gọn gọn th
* Trước khi bắt tay vào làm và trước khi push lên nhánh của mình nhớ git merge để cập nhật các phần việc của các thành viên khác **Tuyệt đối đừng dùng rebase vì nó có thể xóa cái lịch sử commit, trong file pdf có ghi "The commit history is the basis for assessing each member's contribution"**
* Xóa file nào đó thì cứ xóa bình thường sau đó nhớ **git add** lại rồi commit rồi push lên nhánh của mình **đừng nghĩ đã add rồi sau đó lại xóa thì nó vẫn còn ở staging, git vẫn cập nhật nó trên branch khi mình push**
