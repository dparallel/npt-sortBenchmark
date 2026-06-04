# Cấu trúc dữ liệu và giải thuật – CQ2025/6
<sub>DSA Sort Benchmark --- Nhóm "NPT"</sub>

| Tên thành viên | MSSV |
| --- | --- |
| Phạm Minh Nhật | 25120404 |
| Nguyễn Song Phúc | 25120421 |
| Bùi Minh Tiến | 25120444 |

---
## Vấn đề 1: Cài đặt thuật toán ở lần chạy 1

### <u>Problem A: Integer Sort</u>
>- **Thuật toán sử dụng**: Base256 LSD Radix Sort

#### **Cách hoạt động:**
Sắp xếp số nguyên 32-bit qua 4 lượt xử lý, mỗi lượt xét 1 byte (8-bit) từ thấp đến cao. Trước đó, các số có dấu được chuyển sang dạng phù hợp để so sánh bằng cách XOR với 0x80000000, giúp thứ tự của số âm và số dương được bảo toàn. Sau đó, ở mỗi byte, thuật toán đếm tần suất xuất hiện, tính vị trí cộng dồn, rồi phân phối phần tử ổn định (stable) vào mảng temp. Kết thúc mỗi lượt, mảng temp được hoán đổi với mảng chính để tiếp tục xử lý byte tiếp theo cho đến khi hoàn tất cả 4 byte.

#### **Ưu điểm và tối ưu hóa:**
- Base256 Radix Sort có độ phức tạp O(4N), hiệu quả hơn O(NlogN) trên dữ liệu lớn.
- Gộp cả 4 lượt duyệt mảng để đếm phần tử (cho từng byte) thành 1 vòng lặp duy nhất ở bước 2, giúp hạn chế việc truy cập vào RAM (do cache misses).
- Sử dụng pointer swapping thay vì sử dụng mảng phụ để sao chép dữ liệu tại bước 4.

### <u>Problem B: Lexicographical Sort</u>
>- **Thuật toán sử dụng:** MSD Radix Sort.

#### **Cách hoạt động:**
1. Khởi tạo mảng chỉ số và mảng index.
2. Thực hiện phân nhóm tại char_index bằng Counting Sort + đệ quy:
Sử dụng 2 bucket:
	- **Bucket 0 (Short bucket):** Dành cho các chuỗi đã **hết ký tự để xét**.
	- **Bucket 1 đến 26:** Dành cho các ký tự từ **'a' đến 'z'**.
3. Sao chép về mảng index gốc và đệ quy.

#### **Ưu điểm và tối ưu hóa:**
- Độ phức tạp O(N·K), phù hợp với tập dữ liệu lớn.
- Tối ưu hóa bằng việc **sắp xếp bằng index** thay vì swap chuỗi, giúp giảm thiểu tối đa việc dịch chuyển dữ liệu lớn (do swap chuỗi).
- Một số **tối ưu hóa khác:**
	- **Short bucket:** các chuỗi "ngắn" sẽ ngay lập tức rơi vào Bucket[0] và ngưng đệ quy.
	- Không xét "nhóm" có 1 phần tử thông qua việc **kiểm tra if (count[i] > 1)**.

### <u>Problem C: Length-aware Lexicographical String Sort</u>
>- **Thuật toán sử dụng:** Kết hợp 2 thuật toán Counting Sort + MSD Radix Sort.

#### **Cách hoạt động:** 
Tương tự câu B nhưng có thêm 1 hàm để sort kích thước trước khi thực hiện xếp theo từ điển.

1. **Giai đoạn 1: Sắp xếp độ dài chuỗi bằng Counting Sort.**
	1. Duyệt mảng **tìm max_len**. Tạo mảng count[max_len+1] và đếm tần suất số chuỗi có độ dài từ 0 -> max_len.
	2. Tạo và tính mảng cộng dồn pos **(pos[i] = pos[i - 1] + count[i - 1])**.
	3. Duyệt mảng và đưa chỉ số chuỗi vào đúng vị trí (theo độ dài chuỗi) vào 1 mảng phụ temp và sao chép nó về lại mảng "idx" ban đầu.
	4. Sau khi đã copy vào idx thì đưa từng nhóm có > 1 chuỗi để tiếp tục thực hiện MSD Radix Sort.
2. **Giai đoạn 2: Sắp xếp theo từ điển cho các chuỗi cùng độ dài (MSD Radix Sort).** (Tương tự bài B)

#### **Các điểm tối ưu hóa:**
- Ngoài các phương án tối ưu nhóm em đã thực hiện tại câu B, thì việc thêm Counting Sort đã giúp giải quyết (tối ưu hóa) 1 số vấn đề sau:
	- **Giảm thiểu Overhead:** Vì ở length_aware_sort đã sắp xếp các chuỗi theo cùng độ dài nên msd_sort chỉ được gọi trên các chuỗi **có cùng độ dài**, quá trình đệ quy sẽ đồng bộ hơn.
	- **Phân chia "công việc" hiệu quả:** Counting Sort tại giai đoạn 1 có tốc độ gần như là tuyến tính tuyệt đối nhưng lại có thể phân chia mảng lớn thành các mảng con và "lọc" chuỗi tốt. Giúp giữ nguyên được hàm MSD Radix Sort.

---
## Vấn đề 2: Xây dựng test case.

### <u>Problem A: Integer Sort</u>
>**Mục tiêu chính:** Phá vỡ dự đoán rẽ nhánh và phân phối cache để đưa vào worst/near worst-case scenario.

#### 1) Pure Entropy: Mảng số nguyên **ngẫu nhiên 32-bit** được phân phối đều từ INT_MIN -> INT_MAX
<sub>Ví dụ: 38172641, -9127312, 172637126,...</sub>
- **Mục tiêu:** Quicksort, Heap Sort, Cache-sensitive Sort,…
	- Dữ liệu ngẫu nhiên làm giảm hiệu quả cache và tăng số lần truy cập RAM.
	- Đặc biệt với Heap Sort, việc phân bố ko đều buộc các phần tử phải dịch chuyển qua rất nhiều tầng của cây nhị phân, và Heap Sort Cache-efficiency thấp (do truy cập dữ liệu kiểu "nhảy cóc") nên sẽ tốn nhiều thời gian hơn để đọc từ RAM.

#### 2) All Identical: Cả 10^5 phần tử sinh ra đều cùng một số.**
<sub>Ví dụ: 000000… lặp lại 10^5 lần.</sub>
- **Mục tiêu:** MSD Radix Sort
	- MSD Radix Sort hoạt động theo phương pháp "chia để trị", khi **mọi số giống nhau** thì mọi phần tử luôn rơi vào cùng bucket và phải đệ quy **xuống tận bit cuối** chỉ để nhận ra toàn bộ phần tử đều như nhau. 
	- Đồng thời có thể "chặn đứng" Quicksort nếu có partition ko hiệu quả.

#### 3) Alternating Extreme: Sinh số cách xa nhau hết sức có thể
<sub>Ví dụ: INT_MIN, INT_MAX, INT_MIN, INT_MAX,…</sub>
- **Mục tiêu:** Quicksort, paritition-based sort,…
	- Các thuật toán Quicksort, hoặc các sort liên quan khác nhấn mạnh việc sử dụng partition.
Do các số xen kẽ L R L R L R khiến partition sẽ bị swap liên tục giữa vị trí đầu và cuối => Dễ dẫn đến cache miss và tăng thời gian chạy.
	- Dễ làm median-of-3 chọn pivot kém hiệu quả, gây mất cân bằng đệ quy.

#### 4) Binary Noise: Sinh các số 0 và 1 một cách ngẫu nhiên
- **Mục tiêu:** Quicksort dùng pivot đầu mảng/cuối mảng
	- Các quicksort sử dụng pivot đầu/cuối mảng dễ bị đưa về worst case O(n^2) nếu tối ưu kém. Ngoài ra CPU predictor sẽ bị trượt chân liên tục gây tiêu hao thời gian.

#### 5) Organ Pipe: Sinh các số tăng dần tới cực hạn rồi giảm dần
<sub>Ví dụ: 1, 2,3 ,… N/2 ,… 3, 2, 1</sub>
- **Mục tiêu:** Quicksort với median-of-3 pivot
	- Tối đa hóa số lần so sánh chồng chéo vì mid pivot ko đại diện hiệu quả, dẫn tới việc chia pivot lệch và partition ko cân bằng.

### <u>Problem B: Lexicographical Sort</u>
>**Mục tiêu chính:** làm quá tải bộ nhớ hoặc ép đưa về insertion sort.

#### 1) Identical Max Length: Spam toàn bộ chuỗi chứa 100 kí tự ‘a’
- **Mục tiêu:** MSD Radix Sort
	- Các thuật toán mà ko có cơ chế **"kiểm tra trùng lặp"** sẽ phải đệ quy tới tầng cuối cùng dù các chuỗi như nhau, gây tốn thời gian về dễ tràn bộ nhớ.

#### 2) Deep Prefix, Random Suffix: 99 kí tự ‘a’ + 1 kí tự ngẫu nhiên
- **Mục tiêu:** MSD Radix Sort
	- Thuật toán phải đọc đủ 99 kí tự vô nghĩa rồi mới so sánh được ở kí tự 100.
	- Tương tự như 1) nhưng khắc chế được một số thuật toán thiết lập chống all identical (dừng sớm nếu toàn bộ các phần tử trùng nhau trong bucket).

#### 3) Binary Suffix Branch Killer: 99 chữ 'a' + ký tự cuối ngẫu nhiên 'a' hoặc 'b'
- **Mục tiêu:** Các thuật toán có nhiều if-else phức tạp trong vòng lặp lõi như Quicksort (vd như 3-way String Quicksort mà các group khác hay dùng), MSD Radix Sort có fallback
	- Áp dụng bào mòn bộ nhớ bằng 99 kí tự đầu và bẻ gãy branch prediction của CPU ở kí tự cuối.
	- Việc CPU phải đập đi xây lại "đường ống" (do prediction sai) liên tục làm giảm tốc độ xử lí.

#### 4) Pure Random Max Length: Chuỗi ngẫu nhiên dài 100 ký tự
- **Mục tiêu:**: Các thuật toán **sắp xếp gián tiếp** (Indirect Sorting) sử dụng mảng con trỏ hoặc mảng chỉ số
	- Gây nhiều cache miss và làm tăng độ trễ truy cập RAM.
	- Tấn công trực tiếp vào kiến trúc bộ nhớ đệm Cache L1/L2 của CPU. Do các chuỗi hoàn toàn ngẫu nhiên, các con trỏ quản lý mảng chỉ số sẽ nhảy hỗn loạn, phân tán khắp nơi trên vùng nhớ RAM để truy cập dữ liệu chuỗi (Memory Fragmentation).

#### 5) Reversed Sort Max Length: Sinh chuỗi giảm dần cực đại
<sub>Ví dụ : zzzzz….., xxxx….., yyy…. Giảm dần.</sub>
- **Mục tiêu:** Insertion Sort fallback (vd: Timsort), hybrid sort khác,…
	- Một số thuật toán sử dụng insertion sort như 1 backup khi partition nhỏ (thường ở đáy đệ quy), test case này sẽ khiến cho việc fall back về insertion sort là 1 cơn "ác mộng" khi nó phải thực hiện O(n^2) vòng lặp.

### <u>Problem C: Length-aware Lexicographical String Sort</u>
>**Mục tiêu chính:** Đánh mạnh vào việc chia bucket.

#### 1) Crammed Max Bucket: Mọi chuỗi đều dài đúng 100 kí tự
- **Mục tiêu:** Các thuật toán lai (Hybrid) tối ưu bằng độ dài chuỗi.
	- Khiến các thuật toán phân loại theo độ dài chuỗi (length aware sort) phải chạy như bài B.

#### 2) Crammed Prefix Killer: Chuỗi đều dài 100, 95 kí tự ‘a’ + 5 kí tự ngẫu nhiên
- **Mục tiêu:** MSD Radix Sort
	- Khi phải đệ quy tận 95 tầng chỉ để nhận ra nó giống nhau, tốn chi phí khởi tạo mảng đếm count[28] tại mỗi tầng, gây tràn bộ nhớ đệm hoặc có thể tràn bộ nhớ phân tán.

#### 3) Almost Sorted: Đã sắp xếp sẵn, đảo ngẫu nhiên 1%
- **Mục tiêu:** Timsort
	- Khắc chế các kỹ thuật tối ưu dựa trên việc "đoán" xem mảng đã gần như tăng dần hay chưa để giảm số phép so sánh.
	- Timsort phải merge nhiều hơn do các "nhiễu" ảnh hưởng tới quá trình tìm kiếm.

#### 4) Even Length Distribution: Độ dài trải đều từ 10 đến 100
- **Mục tiêu:** Các thuật toán Radix Sort sử dụng mảng động hoặc cấp phát bộ nhớ động bên trong vòng lặp đệ quy
	- Đánh vào chi phí quản lý bộ nhớ. Vì độ dài trải dài và bằng nhau ở các nhóm, thuật toán sẽ phải tạo ra rất nhiều bucket có kích thước vừa phải và sẽ phải liên tục dùng new/delete hoặc resize dễ làm nghẽn CPU

#### 5) Len-100 Binary Noise: 99 ký tự 'a' + 'a' hoặc 'b'
- **Mục tiêu:** Các thuật toán Radix Sort có cơ chế fallback sang thuật toán so sánh
	- Khi kích thước mảng con nhỏ thì thuật toán fallback(thường là Insertion Sort) sẽ chạy cực kì lâu do phải quét nhiều kí tự.

## Vấn đề 3: Cài đặt thuật toán ở lần chạy 2 & tối ưu hoá so với LC1
>**Tổng quan:** Các yêu cầu tương tự lần chạy 1 nhưng các test case trở nên "tinh vi" và dài hơn rất nhiều khiến cho 1 số thuật toán ở lần chạy 1 ko còn là "tối ưu nhất" ở lần chạy 2.

### <u>Problem A: Integer Sort</u>
>- **Thuật toán cài đặt:** Base-65536 Radix Sort kết hợp Block I/O Buffering

#### **Các kĩ thuật tối ưu hóa:**
- **Mở rộng cơ số thành base 65536:** Thay vì xử lý từng byte(8-bit) tốn 4 lượt quét mảng như LC1, thuật toán chia số nguyên 32-bit thành 2 khối 16-bit. Việc này giảm số lượt phân phối từ 4 xuống 2, cắt giảm trực tiếp 50% thao tác ghi vào bộ nhớ.
- **Ko cấp phát động:** Loại bỏ hoàn toàn cấu trúc vector và các lệnh khởi tạo mảng động. Toàn bộ mảng dữ liệu và mảng phụ trợ (temp, count) được khai báo tĩnh ở phạm vi toàn cục, giúp tiết kiệm thời gian cấp phát bộ nhớ heap từ hệ điều hành.
- **Xử lý số âm bằng bitwise cục bộ:** Thay vì phải duyệt mảng để XOR 0x80000000 nhằm đồng bộ trục số âm/dương ở nhiều bước, thuật toán chỉ thực hiện phép XOR 0x8000 trực tiếp lên index khi đang phân phối khối 16-bit cao để loại bỏ hoàn toàn các vòng lặp trước và sau xử lý dấu.
- **Dùng custom IO:** Bỏ qua luồng cin/cout do chi phí overhead cao. Sử dụng fread và fwrite để nạp toàn bộ dữ liệu vào một mảng đệm kích thước 4MB thông qua một lần gọi hệ thống. Kết hợp kỹ thuật đặt \0 ở cuối mảng đệm để parse ký tự thành số nguyên mà không cần lệnh kiểm tra biên.

### <u>Problem B: Lexicographical Sort</u>
>- **Thuật toán cài đặt:** Hybrid MSD Radix Sort

#### **Các kĩ thuật tối ưu hóa:**
- **Thay đổi cấu trúc lưu dữ liệu:** Thay vì sử dụng vector thì khai báo mảng tĩnh toàn cục, giúp tăng tốc độ truy cập dữ liệu.
- **Áp dụng Hybrid Sorting:** **Insertion Sort** đã được tích hợp làm **fallback** khi các mảng con nhỏ hơn 20. Tối ưu hóa thời gian chạy và giảm số tầng đệ quy sâu.
- **Tối ưu cắt tỉa đệ quy:** Trong tình huống gặp các chuỗi trong đoạn đang xét có hậu tố giống hệt nhau (trùng lặp hoàn toàn) thì sẽ dừng đệ quy ngay lập tức.
- Khai báo toàn cục cho các mảng "cố định" (mảng idx,…) để giảm thiểu chi phí khi truyền tham số qua hàm.

### <u>Problem C: Length-aware Lexicographical String Sort</u>
>- **Thuật toán cài đặt:** Iterative Multi-Key Quicksort kết hợp Counting Sort

#### **Các kĩ thuật tối ưu hóa:**
- **Quản lý con trỏ tĩnh:** Bỏ hoàn toàn cấp phát động và dùng mảng tĩnh toàn cục lưu con trỏ trỏ trực tiếp đến chuỗi vì thao tác trực tiếp trên con trỏ giúp giảm thiểu thời gian truy xuất và khắc phục hiện tượng cache miss.
- **Đổi thuật toán:** MKQS xử lý rất tốt các mảng chứa chuỗi có tiền tố trùng lặp kéo dài (điểm yếu MSD Radix Sort) nhờ cơ chế phân hoạch 3 nhánh. Hơn nữa, đệ quy được khử hoàn toàn bằng một cấu trúc stack tự tạo, bảo vệ chương trình khỏi lỗi tràn ngăn xếp trên các test case cố tình gây mất cân bằng.
- **Tích hợp Insertion Sort:** Áp dụng fallback về thuật toán Insertion Sort khi kích thước mảng phân hoạch tụt xuống dưới 16 phần tử để cắt giảm thời gian chọn trục.
- **Tối ưu luồng xuất:** Thay vì xuất dữ liệu thông thường, thuật toán tận dụng độ dài chuỗi đã biết sẵn từ bước Counting Sort để đẩy thẳng vào lệnh cout.write. Kĩ thuật này chặn đứng hoàn toàn việc thư viện chuẩn ngầm duyệt lại chuỗi để tìm kí tự kết thúc.
