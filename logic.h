#pragma once
#ifndef LOGIC_H
#define LOGIC_H

#include "model.h"
#include <string>
#include <fstream>
#include <cctype>
#include <sstream>

using std::string;
using std::ofstream;
using std::ifstream;
using std::stringstream;
using std::getline;
using std::to_string;
using std::stoi;
using std::stof;
using std::endl;

// ========================================================
// 1. NHÓM CHUẨN HÓA VÀ XỬ LÝ CHUỖI
// ========================================================

// Hàm chuyển toàn bộ thành chữ In Hoa và xóa mọi khoảng trắng (dành cho Mã)
inline void inHoaToanBo(string &str) {
    string temp = "";
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] != ' ') {
            temp += toupper(static_cast<unsigned char>(str[i]));
        }
    }
    str = temp;
}

// Hàm chuẩn hóa Tên: Xóa khoảng trắng thừa và Viết hoa chữ cái đầu mỗi từ
inline void chuanHoaChuoi(string &str) {
    // 1. Xóa khoảng trắng ở đầu
    while (str.length() > 0 && str[0] == ' ') {
        str.erase(0, 1);
    }
    // 2. Xóa khoảng trắng ở cuối
    while (str.length() > 0 && str[str.length() - 1] == ' ') {
        str.erase(str.length() - 1, 1);
    }
    if (str.length() == 0) return;

    // 3. Chuẩn hóa hoa thường và khoảng trắng giữa
    string result = "";
    bool inSpace = false;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] == ' ') {
            if (!inSpace) {
                result += ' ';
                inSpace = true;
            }
        } else {
            if (result.length() == 0 || result[result.length() - 1] == ' ') {
                result += toupper(static_cast<unsigned char>(str[i]));
            } else {
                result += tolower(static_cast<unsigned char>(str[i]));
            }
            inSpace = false;
        }
    }
    str = result;
}

// ========================================================
// RÀNG BUỘC DỮ LIỆU NGẶT NGHÈO (STRICT VALIDATION HELPERS)
// ========================================================

// Kiểm tra Tên hợp lệ (chỉ 1 từ duy nhất, không dấu cách, chỉ gồm chữ cái A-Z, a-z)
inline bool kiemTraTenHopLe(const string &ten) {
    if (ten.empty()) return false;
    for (char c : ten) {
        if (!isalpha(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// Kiểm tra Họ hợp lệ (chỉ chữ cái và khoảng trắng, không số, không ký tự đặc biệt)
inline bool kiemTraHoHopLe(const string &ho) {
    if (ho.empty()) return false;
    for (char c : ho) {
        if (!isalpha(static_cast<unsigned char>(c)) && c != ' ') return false;
    }
    return true;
}

// Kiểm tra Phái hợp lệ (chỉ chấp nhận Nam hoặc Nu, không phân biệt hoa thường) và tự động chuẩn hóa
inline bool kiemTraPhaiHopLe(string &phai) {
    string p = "";
    for (char c : phai) {
        if (c != ' ') p += tolower(static_cast<unsigned char>(c));
    }
    if (p == "nam") { phai = "Nam"; return true; }
    if (p == "nu") { phai = "Nu"; return true; }
    return false;
}

// Kiểm tra Số điện thoại hợp lệ (chuẩn 10 chữ số, bắt đầu bằng số 0)
inline bool kiemTraSoDienThoaiHopLe(const string &sdt) {
    if (sdt.length() != 10) return false;
    if (sdt[0] != '0') return false;
    for (char c : sdt) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// Kiểm tra Niên khóa hợp lệ (định dạng YYYY-YYYY, năm sau = năm trước + 1, năm >= 2000)
inline bool kiemTraNienKhoaHopLe(const string &nk) {
    if (nk.length() != 9) return false;
    if (nk[4] != '-') return false;
    for (int i = 0; i < 9; i++) {
        if (i != 4 && !isdigit(static_cast<unsigned char>(nk[i]))) return false;
    }
    try {
        int nam1 = stoi(nk.substr(0, 4));
        int nam2 = stoi(nk.substr(5, 4));
        if (nam1 < 2000 || nam2 != nam1 + 1) return false;
    } catch (...) {
        return false;
    }
    return true;
}

// Kiểm tra Điểm số hợp lệ (0.0 đến 10.0)
inline bool kiemTraDiemHopLe(float diem) {
    return (diem >= 0.0f && diem <= 10.0f);
}

// ========================================================
// 2. NHÓM THUẬT TOÁN: MÔN HỌC (CÂY NHỊ PHÂN CÂN BẰNG - AVL)
// ========================================================

inline int layChieuCaoNodeMH(treeMH t) {
    return (t == NULL) ? 0 : t->height;
}

inline int layHeSoCanBangMH(treeMH t) {
    return (t == NULL) ? 0 : (layChieuCaoNodeMH(t->left) - layChieuCaoNodeMH(t->right));
}

inline void capNhatChieuCaoMH(treeMH t) {
    if (t == NULL) return;
    int hl = layChieuCaoNodeMH(t->left);
    int hr = layChieuCaoNodeMH(t->right);
    t->height = 1 + (hl > hr ? hl : hr);
}

inline treeMH xoayPhaiMH(treeMH y) {
    treeMH x = y->left;
    treeMH T2 = x->right;
    x->right = y;
    y->left = T2;
    capNhatChieuCaoMH(y);
    capNhatChieuCaoMH(x);
    return x;
}

inline treeMH xoayTraiMH(treeMH x) {
    treeMH y = x->right;
    treeMH T2 = y->left;
    y->left = x;
    x->right = T2;
    capNhatChieuCaoMH(x);
    capNhatChieuCaoMH(y);
    return y;
}

inline treeMH canBangNodeMH(treeMH node) {
    if (node == NULL) return NULL;
    capNhatChieuCaoMH(node);
    int bf = layHeSoCanBangMH(node);

    if (bf > 1) {
        if (layHeSoCanBangMH(node->left) < 0) {
            node->left = xoayTraiMH(node->left);
        }
        return xoayPhaiMH(node);
    }
    if (bf < -1) {
        if (layHeSoCanBangMH(node->right) > 0) {
            node->right = xoayPhaiMH(node->right);
        }
        return xoayTraiMH(node);
    }
    return node;
}

// Tìm kiếm node môn học theo mã môn học
inline treeMH timKiemMonHoc(treeMH t, const string &maMH) {
    if (t == NULL) return NULL;
    if (t->mh.MAMH == maMH) return t;
    if (maMH < t->mh.MAMH) return timKiemMonHoc(t->left, maMH);
    return timKiemMonHoc(t->right, maMH);
}

// Kiểm tra mã môn học có tồn tại trên cây hay không
inline bool kiemTraMAMH(treeMH t, const string &maMH) {
    return (timKiemMonHoc(t, maMH) != NULL);
}

// Chèn môn học mới vào cây AVL. Trả về true nếu thành công, false nếu trùng mã
inline bool insertMH(treeMH &t, const Monhoc &mh) {
    if (t == NULL) {
        t = new nodeMH;
        t->mh = mh;
        t->left = NULL;
        t->right = NULL;
        t->height = 1;
        return true;
    }
    bool ok = false;
    if (mh.MAMH < t->mh.MAMH) {
        ok = insertMH(t->left, mh);
    } else if (mh.MAMH > t->mh.MAMH) {
        ok = insertMH(t->right, mh);
    } else {
        return false; // Trùng mã môn học
    }
    if (ok) {
        t = canBangNodeMH(t);
    }
    return ok;
}

// Xóa môn học khỏi cây AVL. Trả về true nếu xóa thành công, false nếu không tìm thấy
inline bool xoaNodeMonHoc(treeMH &t, const string &maMH) {
    if (t == NULL) return false;

    bool ok = false;
    if (maMH < t->mh.MAMH) {
        ok = xoaNodeMonHoc(t->left, maMH);
    } else if (maMH > t->mh.MAMH) {
        ok = xoaNodeMonHoc(t->right, maMH);
    } else {
        ok = true;
        if (t->left == NULL || t->right == NULL) {
            treeMH p = t;
            t = (t->left != NULL) ? t->left : t->right;
            delete p;
        } else {
            treeMH temp = t->right;
            while (temp->left != NULL) {
                temp = temp->left;
            }
            t->mh = temp->mh;
            xoaNodeMonHoc(t->right, temp->mh.MAMH);
        }
    }
    if (ok && t != NULL) {
        t = canBangNodeMH(t);
    }
    return ok;
}

// Đếm tổng số môn học hiện có trên cây
inline int demSoMonHoc(treeMH t) {
    if (t == NULL) return 0;
    return 1 + demSoMonHoc(t->left) + demSoMonHoc(t->right);
}

// Duyệt LNR để đổ toàn bộ môn học ra mảng tuyến tính
inline void doMonHocVaoMang(treeMH t, Monhoc arr[], int &index) {
    if (t != NULL) {
        doMonHocVaoMang(t->left, arr, index);
        arr[index++] = t->mh;
        doMonHocVaoMang(t->right, arr, index);
    }
}

// ========================================================
// THUẬT TOÁN QUICKSORT PHÂN HOẠCH HOARE (O(N log N))
// ========================================================

// Hàm QuickSort tổng quát sử dụng comparator tuỳ biến
template <typename T, typename Compare>
inline void quickSort(T arr[], int left, int right, Compare comp) {
    if (left >= right) return;
    int i = left;
    int j = right;
    T pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (comp(arr[i], pivot)) i++;
        while (comp(pivot, arr[j])) j--;
        if (i <= j) {
            T temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) quickSort(arr, left, j, comp);
    if (i < right) quickSort(arr, i, right, comp);
}

// Thuật toán QuickSort tường minh sắp xếp mảng môn học theo Tên (Alphabet) - O(N log N)
inline void quickSortMonHocTheoTen(Monhoc arr[], int left, int right) {
    if (left >= right) return;
    int i = left;
    int j = right;
    string pivot = arr[(left + right) / 2].TENMH;

    while (i <= j) {
        while (arr[i].TENMH < pivot) i++;
        while (arr[j].TENMH > pivot) j--;
        if (i <= j) {
            Monhoc temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) quickSortMonHocTheoTen(arr, left, j);
    if (i < right) quickSortMonHocTheoTen(arr, i, right);
}

// Sắp xếp mảng môn học theo Tên Môn Học (Alphabet) bằng QuickSort - Phục vụ chức năng f
inline void sapXepMonHocTheoTen(Monhoc arr[], int total) {
    if (total > 1) {
        quickSortMonHocTheoTen(arr, 0, total - 1);
    }
}

// ========================================================
// 3. NHÓM THUẬT TOÁN: LỚP & SINH VIÊN (MẢNG TUYẾN TÍNH & DSLK)
// ========================================================

// Tìm kiếm lớp theo mã lớp, trả về vị trí index trong mảng hoặc -1 nếu không thấy
inline int timKiemLop(DS_LOP &dslop, const string &maLop) {
    for (int i = 0; i < dslop.n; i++) {
        if (dslop.nodes[i].MALOP == maLop) {
            return i;
        }
    }
    return -1;
}

// Thêm một lớp mới vào danh sách.
// Trả về: 1 nếu thành công, 0 nếu trùng mã, -1 nếu danh sách đã đầy
inline int themLop(DS_LOP &dslop, const Lop &lopMoi) {
    if (dslop.n >= MAXLOP) return -1;
    if (timKiemLop(dslop, lopMoi.MALOP) != -1) return 0;
    dslop.nodes[dslop.n] = lopMoi;
    dslop.nodes[dslop.n].dssv = NULL;
    dslop.nodes[dslop.n].soSV = 0;
    dslop.n++;
    return 1;
}

// Giữ lại hàm insertLop nguyên bản trả về bool
inline bool insertLop(DS_LOP &dslop, const Lop &lopMoi) {
    return (themLop(dslop, lopMoi) == 1);
}

// Kiểm tra lớp tại vị trí index có sinh viên nào hay không
inline bool lopCoSinhVien(DS_LOP &dslop, int index) {
    if (index < 0 || index >= dslop.n) return false;
    return (dslop.nodes[index].soSV > 0);
}

// Xóa lớp tại vị trí index và dồn mảng
inline bool xoaLop(DS_LOP &dslop, int index) {
    if (index < 0 || index >= dslop.n) return false;
    for (int i = index; i < dslop.n - 1; i++) {
        dslop.nodes[i] = dslop.nodes[i + 1];
    }
    dslop.n--;
    return true;
}

// Kiểm tra mã sinh viên đã tồn tại ở bất kỳ lớp nào trên toàn trường hay chưa
inline bool kiemTraSinhVienTonTai(DS_LOP &dslop, const string &maSV) {
    for (int i = 0; i < dslop.n; i++) {
        PTRSV p = dslop.nodes[i].dssv;
        while (p != NULL) {
            if (p->sv.MASV == maSV) return true;
            p = p->next;
        }
    }
    return false;
}

// Lấy Họ và Tên đầy đủ của sinh viên dựa vào mã sinh viên
inline string layTenSinhVien(DS_LOP &dslop, const string &maSV) {
    for (int i = 0; i < dslop.n; i++) {
        PTRSV p = dslop.nodes[i].dssv;
        while (p != NULL) {
            if (p->sv.MASV == maSV) {
                return p->sv.HO + " " + p->sv.TEN;
            }
            p = p->next;
        }
    }
    return "Khong tim thay";
}

// So sánh 2 sinh viên theo Tên rồi đến Họ để sắp xếp Alphabet
inline bool canDoiCho(const Sinhvien &sv1, const Sinhvien &sv2) {
    if (sv1.TEN > sv2.TEN) return true;
    if (sv1.TEN == sv2.TEN) {
        if (sv1.HO > sv2.HO) return true;
    }
    return false;
}

// Sắp xếp danh sách liên kết đơn sinh viên
inline void sapXepSinhVien(PTRSV &First) {
    if (First == NULL || First->next == NULL) return;
    for (PTRSV p = First; p->next != NULL; p = p->next) {
        for (PTRSV q = p->next; q != NULL; q = q->next) {
            if (canDoiCho(p->sv, q->sv)) {
                Sinhvien temp = p->sv;
                p->sv = q->sv;
                q->sv = temp;
            }
        }
    }
}

// Chèn sinh viên vào danh sách liên kết của lớp (tăng dần Tên, Họ) và cập nhật soSV
inline void insertSinhVien(Lop &lop, const Sinhvien &sv) {
    PTRSV p = new nodeSV;
    p->sv = sv;
    p->next = NULL;

    if (lop.dssv == NULL || canDoiCho(lop.dssv->sv, sv)) {
        p->next = lop.dssv;
        lop.dssv = p;
        lop.soSV++;
        return;
    }

    PTRSV current = lop.dssv;
    while (current->next != NULL && !canDoiCho(current->next->sv, sv)) {
        current = current->next;
    }
    p->next = current->next;
    current->next = p;
    lop.soSV++;
}

// Đổ danh sách sinh viên từ DSLK ra mảng tạm
inline void doSinhVienVaoMang(PTRSV First, Sinhvien arr[]) {
    int idx = 0;
    PTRSV p = First;
    while (p != NULL) {
        arr[idx++] = p->sv;
        p = p->next;
    }
}

// Tìm kiếm sinh viên trong DSLK của một lớp
inline PTRSV timKiemSinhVienTrongLop(PTRSV First, const string &maSV) {
    PTRSV p = First;
    while (p != NULL && p->sv.MASV != maSV) {
        p = p->next;
    }
    return p;
}

// Xóa sinh viên khỏi DSLK của một lớp theo mã sinh viên và cập nhật soSV
inline bool xoaSinhVienKhoiLop(Lop &lop, const string &maSV) {
    PTRSV pXoa = lop.dssv;
    PTRSV truoc = NULL;
    while (pXoa != NULL && pXoa->sv.MASV != maSV) {
        truoc = pXoa;
        pXoa = pXoa->next;
    }
    if (pXoa == NULL) return false;
    if (truoc == NULL) {
        lop.dssv = pXoa->next;
    } else {
        truoc->next = pXoa->next;
    }
    delete pXoa;
    if (lop.soSV > 0) lop.soSV--;
    return true;
}

// ========================================================
// 4. NHÓM THUẬT TOÁN: LỚP TÍN CHỈ & ĐĂNG KÝ
// ========================================================

// Chèn một Lớp Tín Chỉ mới vào mảng con trỏ
inline bool insertLTC(DS_LTC &dsltc, const Loptinchi &ltc) {
    if (dsltc.n >= MAXLTC) return false;
    dsltc.nodes[dsltc.n] = new Loptinchi;
    *dsltc.nodes[dsltc.n] = ltc;
    if (dsltc.nodes[dsltc.n]->dssvdk == NULL) dsltc.nodes[dsltc.n]->soSVDK = 0;
    if (dsltc.nodes[dsltc.n]->MALOPTC >= dsltc.nextMaLTC) {
        dsltc.nextMaLTC = dsltc.nodes[dsltc.n]->MALOPTC + 1;
    }
    dsltc.n++;
    return true;
}

// Tìm vị trí LTC theo MALOPTC. Mặc định chỉ tìm lớp chưa hủy (trừ khi baoGomDaHuy = true)
inline int timKiemLTC(DS_LTC &dsltc, int maLTC, bool baoGomDaHuy = false) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && dsltc.nodes[i]->MALOPTC == maLTC && (baoGomDaHuy || !dsltc.nodes[i]->HUYLOP)) {
            return i;
        }
    }
    return -1;
}

// Kiểm tra LTC còn đang hoạt động (chưa hủy và đang mở đăng ký trong kỳ)
inline bool ltcDangMoDangKy(const Loptinchi* ltc) {
    return (ltc != NULL && !ltc->HUYLOP && ltc->dangMo);
}

// Kiểm tra mã LTC đã từng tồn tại trong hệ thống hay chưa (bao gồm cả lớp đã hủy)
inline bool kiemTraTrungMaLTC(DS_LTC &dsltc, int maLTC) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && dsltc.nodes[i]->MALOPTC == maLTC) {
            return true;
        }
    }
    return false;
}

// Đếm số lớp tín chỉ đang hoạt động (chưa hủy và đang mở đăng ký), tùy chọn lọc theo Niên khóa & Học kỳ
inline int demLTCHoatDong(DS_LTC &dsltc, const string &nienKhoa = "", int hocKy = 0) {
    int count = 0;
    for (int i = 0; i < dsltc.n; i++) {
        if (ltcDangMoDangKy(dsltc.nodes[i])) {
            bool hopLeNK = nienKhoa.empty() || (dsltc.nodes[i]->NIENKHOA == nienKhoa);
            bool hopLeHK = (hocKy <= 0) || (dsltc.nodes[i]->HOCKY == hocKy);
            if (hopLeNK && hopLeHK) count++;
        }
    }
    return count;
}

// Trích xuất các lớp tín chỉ đang hoạt động (đang mở & chưa hủy) ra mảng con trỏ
inline void layDanhSachLTCHoatDong(DS_LTC &dsltc, Loptinchi* arrLTC[], const string &nienKhoa = "", int hocKy = 0) {
    int idx = 0;
    for (int i = 0; i < dsltc.n; i++) {
        if (ltcDangMoDangKy(dsltc.nodes[i])) {
            bool hopLeNK = nienKhoa.empty() || (dsltc.nodes[i]->NIENKHOA == nienKhoa);
            bool hopLeHK = (hocKy <= 0) || (dsltc.nodes[i]->HOCKY == hocKy);
            if (hopLeNK && hopLeHK) arrLTC[idx++] = dsltc.nodes[i];
        }
    }
}

// Chèn một lượt đăng ký vào đầu danh sách dssvdk và cập nhật soSVDK
inline void insertDangKy(Loptinchi &ltc, const Dangky &dk) {
    PTRDK p = new nodeDK;
    p->dk = dk;
    p->next = ltc.dssvdk;
    ltc.dssvdk = p;
    if (!dk.HUYDK) ltc.soSVDK++;
}

// Kiểm tra sinh viên đã đăng ký LTC hay chưa (chỉ xét lượt đăng ký đang có hiệu lực)
inline bool kiemTraSinhVienDaDangKyLTC(PTRDK First, const string &maSV) {
    for (PTRDK p = First; p != NULL; p = p->next) {
        if (p->dk.MASV == maSV && !p->dk.HUYDK) return true;
    }
    return false;
}

// Giải phóng danh sách liên kết đơn Đăng ký trong 1 Lớp tín chỉ
inline void giaiPhongDSDK(PTRDK &First) {
    while (First != NULL) {
        PTRDK temp = First;
        First = First->next;
        delete temp;
    }
}

// Kiểm tra LTC có thuộc (nienKhoa, hocKy) và bị thiếu SV tối thiểu hay không
inline bool ltcThieuSVTheoKy(const Loptinchi* ltc, const string &nienKhoa, int hocKy) {
    if (ltc == NULL || ltc->HUYLOP) return false;
    bool hopLeNK = nienKhoa.empty() || (ltc->NIENKHOA == nienKhoa);
    bool hopLeHK = (hocKy <= 0) || (ltc->HOCKY == hocKy);
    return hopLeNK && hopLeHK && (ltc->soSVDK < ltc->SOSVMIN);
}

// Đếm số LTC đủ điều kiện tự động hủy theo Niên khóa & Học kỳ (soSVDK < SOSVMIN)
inline int demLTCDuDieuKienHuy(DS_LTC &dsltc, const string &nienKhoa = "", int hocKy = 0) {
    int count = 0;
    for (int i = 0; i < dsltc.n; i++) {
        if (ltcThieuSVTheoKy(dsltc.nodes[i], nienKhoa, hocKy)) count++;
    }
    return count;
}

// Tự động hủy các LTC có số SV đăng ký < SOSVMIN trong 1 niên khóa, học kỳ (Mục h của Đề bài)
// Trả về số lớp đã bị hủy
inline int tuDongHuyLopTinChi(DS_LTC &dsltc, const string &nienKhoa = "", int hocKy = 0) {
    int soLopBiHuy = 0;
    for (int i = 0; i < dsltc.n; i++) {
        if (ltcThieuSVTheoKy(dsltc.nodes[i], nienKhoa, hocKy)) {
            dsltc.nodes[i]->HUYLOP = true;
            dsltc.nodes[i]->dangMo = false;
            soLopBiHuy++;
        }
    }
    return soLopBiHuy;
}

// Xóa hẳn 1 LTC khỏi mảng con trỏ DS_LTC (Câu a):
// Trả về: 1 nếu xóa thành công, 0 nếu không tìm thấy, -1 nếu lớp đang có SV đăng ký không thể xóa
inline int xoaLTC(DS_LTC &dsltc, int maLTC) {
    int idx = timKiemLTC(dsltc, maLTC, true);
    if (idx == -1) return 0;
    if (dsltc.nodes[idx]->soSVDK > 0) return -1;
    giaiPhongDSDK(dsltc.nodes[idx]->dssvdk);
    delete dsltc.nodes[idx];
    for (int i = idx; i < dsltc.n - 1; i++) {
        dsltc.nodes[i] = dsltc.nodes[i + 1];
    }
    dsltc.nodes[dsltc.n - 1] = NULL;
    dsltc.n--;
    return 1;
}

// Hủy một LTC:
// Trả về: 1 nếu hủy thành công, 0 nếu không tìm thấy, -1 nếu lớp đang có SV đăng ký không thể hủy
inline int huyLopTinChi(DS_LTC &dsltc, int maLTC) {
    int idx = timKiemLTC(dsltc, maLTC);
    if (idx == -1) return 0;
    if (dsltc.nodes[idx]->soSVDK > 0) return -1;
    dsltc.nodes[idx]->HUYLOP = true;
    dsltc.nodes[idx]->dangMo = false;
    return 1;
}


// Tìm lượt đăng ký của một SV trong LTC
inline PTRDK timKiemDangKy(PTRDK First, const string &maSV) {
    PTRDK p = First;
    while (p != NULL && p->dk.MASV != maSV) {
        p = p->next;
    }
    return p;
}

// Đăng ký một sinh viên vào LTC:
// Trả về: 1 (thành công), 0 (LTC không tồn tại / đã hủy), -1 (đã đăng ký), -2 (đã đầy), -3 (LTC đã ngừng mở), -4 (trùng môn cùng kỳ)
inline int dangKyLTC(DS_LTC &dsltc, int maLTC, const string &maSV, const string &maLop = "") {
    int idx = timKiemLTC(dsltc, maLTC);
    if (idx == -1) return 0;
    if (!dsltc.nodes[idx]->dangMo) return -3;

    PTRDK p = timKiemDangKy(dsltc.nodes[idx]->dssvdk, maSV);
    if (p != NULL && !p->dk.HUYDK) return -1; // Đang đăng ký rồi

    // Chặn đăng ký 2 nhóm khác nhau của cùng 1 môn trong cùng Niên khóa & Học kỳ (vẫn cho học lại ở kỳ khác)
    const Loptinchi* target = dsltc.nodes[idx];
    for (int i = 0; i < dsltc.n; i++) {
        if (i != idx && dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP &&
            dsltc.nodes[i]->MAMH == target->MAMH &&
            dsltc.nodes[i]->NIENKHOA == target->NIENKHOA &&
            dsltc.nodes[i]->HOCKY == target->HOCKY &&
            kiemTraSinhVienDaDangKyLTC(dsltc.nodes[i]->dssvdk, maSV)) {
            return -4;
        }
    }

    int count = dsltc.nodes[idx]->soSVDK;
    if (count >= dsltc.nodes[idx]->SOSVMAX) return -2;

    if (p != NULL) {
        // Sinh viên đã từng đăng ký và đã hủy, nay đăng ký lại
        p->dk.HUYDK = false;
        if (p->dk.MALOP.empty() && !maLop.empty()) p->dk.MALOP = maLop;
        dsltc.nodes[idx]->soSVDK++;
        return 1;
    }

    Dangky dkMoi;
    dkMoi.MASV = maSV;
    dkMoi.DIEM = -1.0f; // Chưa có điểm
    dkMoi.HUYDK = false;
    dkMoi.MALOP = maLop;
    insertDangKy(*dsltc.nodes[idx], dkMoi);
    return 1;
}

// Hủy đăng ký của một sinh viên khỏi LTC (đánh dấu HUYDK = true theo chuẩn đề bài):
// Trả về: 1 (thành công), 0 (LTC không tồn tại), -1 (chưa đăng ký hoặc đã hủy), -2 (LTC đã ngừng mở), -3 (SV đã có điểm)
inline int huyDangKyLTC(DS_LTC &dsltc, int maLTC, const string &maSV) {
    int idx = timKiemLTC(dsltc, maLTC);
    if (idx == -1) return 0;

    PTRDK p = timKiemDangKy(dsltc.nodes[idx]->dssvdk, maSV);
    if (p == NULL || p->dk.HUYDK) return -1;
    if (!dsltc.nodes[idx]->dangMo) return -2;
    if (p->dk.DIEM >= 0) return -3;

    p->dk.HUYDK = true;
    if (dsltc.nodes[idx]->soSVDK > 0) dsltc.nodes[idx]->soSVDK--;
    return 1;
}

// Tính số môn và tổng số tín chỉ sinh viên đã đăng ký hợp lệ trong (nienKhoa, hocKy)
inline void tinhTongTinChiDangKyTheoKy(DS_LTC &dsltc, treeMH dsmh, const string &maSV,
                                       const string &nienKhoa, int hocKy,
                                       int &soMonDK, int &tongTC) {
    soMonDK = 0;
    tongTC = 0;
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP) {
            bool hopLeNK = nienKhoa.empty() || (dsltc.nodes[i]->NIENKHOA == nienKhoa);
            bool hopLeHK = (hocKy <= 0) || (dsltc.nodes[i]->HOCKY == hocKy);
            if (hopLeNK && hopLeHK && kiemTraSinhVienDaDangKyLTC(dsltc.nodes[i]->dssvdk, maSV)) {
                soMonDK++;
                treeMH nodeMH = timKiemMonHoc(dsmh, dsltc.nodes[i]->MAMH);
                if (nodeMH != NULL) {
                    tongTC += nodeMH->mh.STC_LT + nodeMH->mh.STC_TH;
                }
            }
        }
    }
}

// Đổ danh sách đăng ký của một LTC ra mảng tạm
inline void doDangKyVaoMang(PTRDK First, Dangky arr[]) {
    int idx = 0;
    PTRDK p = First;
    while (p != NULL) {
        arr[idx++] = p->dk;
        p = p->next;
    }
}


// Cập nhật điểm cho một sinh viên trong LTC
inline bool capNhatDiemSinhVien(DS_LTC &dsltc, int maLTC, const string &maSV, float diem) {
    int idx = timKiemLTC(dsltc, maLTC);
    if (idx == -1) return false;
    PTRDK p = timKiemDangKy(dsltc.nodes[idx]->dssvdk, maSV);
    if (p == NULL) return false;
    p->dk.DIEM = diem;
    return true;
}

// Kiểm tra Môn học đã mở Lớp Tín Chỉ hay chưa (dùng chặn xóa Môn học nếu đã mở LTC)
inline bool kiemTraMonHocDaMoLTC(DS_LTC &dsltc, const string &maMH) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && dsltc.nodes[i]->MAMH == maMH) {
            return true;
        }
    }
    return false;
}

// Kiểm tra Sinh viên đã từng đăng ký bất kỳ LTC nào hay chưa (dùng chặn xóa Sinh viên)
inline bool kiemTraSinhVienDaDangKyLTCNaoChua(DS_LTC &dsltc, const string &maSV) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL) {
            for (PTRDK p = dsltc.nodes[i]->dssvdk; p != NULL; p = p->next) {
                if (p->dk.MASV == maSV) return true;
            }
        }
    }
    return false;
}

// Kiểm tra xem Môn học trong cùng Niên khóa, Học kỳ đã mở cho Nhóm này chưa (chặn trùng LTC)
inline bool kiemTraLtcTrungNhom(DS_LTC &dsltc, const string &nienKhoa, int hocKy, const string &maMH, int nhom, int maLTCHienTai = -1) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP) {
            if (dsltc.nodes[i]->MALOPTC != maLTCHienTai &&
                dsltc.nodes[i]->NIENKHOA == nienKhoa &&
                dsltc.nodes[i]->HOCKY == hocKy &&
                dsltc.nodes[i]->MAMH == maMH &&
                dsltc.nodes[i]->NHOM == nhom) {
                return true;
            }
        }
    }
    return false;
}

// ========================================================
// 5. NHÓM ĐIỂM & BÁO CÁO THỐNG KÊ
// ========================================================

// Lấy điểm cao nhất của một Sinh Viên trong một Môn Học (quét toàn bộ LTC không bị hủy)
inline float layDiemMonHoc(const string &maSV, const string &maMH, DS_LTC &dsltc) {
    float maxDiem = -1; // -1 nghĩa là chưa đăng ký hoặc chưa có điểm
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP && dsltc.nodes[i]->MAMH == maMH) {
            for (PTRDK p = dsltc.nodes[i]->dssvdk; p != NULL; p = p->next) {
                if (p->dk.MASV == maSV && !p->dk.HUYDK) {
                    if (p->dk.DIEM > maxDiem) maxDiem = p->dk.DIEM;
                }
            }
        }
    }
    return maxDiem;
}

// Lấy danh sách kết quả học tập và tính GPA của một sinh viên (chỉ tính môn đã có điểm >= 0, học lại lấy điểm cao nhất)
inline void tinhBangDiemCaNhan(const string &maSV, DS_LTC &dsltc, treeMH dsmh,
                              KetQuaHocTap arrKQ[], int &soMon, float &gpa, int &tongTC) {
    soMon = 0;
    tongTC = 0;
    float tongDiem = 0;

    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP) {
            for (PTRDK p = dsltc.nodes[i]->dssvdk; p != NULL; p = p->next) {
                if (p->dk.MASV == maSV && !p->dk.HUYDK && p->dk.DIEM >= 0) {
                    treeMH nodeMH = timKiemMonHoc(dsmh, dsltc.nodes[i]->MAMH);
                    if (nodeMH != NULL) {
                        // Kiểm tra môn này đã có trong mảng chưa (xử lý học lại)
                        bool daCo = false;
                        for (int k = 0; k < soMon; k++) {
                            if (arrKQ[k].MAMH == dsltc.nodes[i]->MAMH) {
                                daCo = true;
                                if (p->dk.DIEM > arrKQ[k].DIEM) {
                                    arrKQ[k].DIEM = p->dk.DIEM;
                                }
                                break;
                            }
                        }
                        if (!daCo) {
                            arrKQ[soMon].MAMH = dsltc.nodes[i]->MAMH;
                            arrKQ[soMon].TENMH = nodeMH->mh.TENMH;
                            arrKQ[soMon].STC = nodeMH->mh.STC_LT + nodeMH->mh.STC_TH;
                            arrKQ[soMon].DIEM = p->dk.DIEM;
                            soMon++;
                        }
                    }
                }
            }
        }
    }

    // Tính GPA (chỉ các môn đã có điểm >= 0)
    for (int i = 0; i < soMon; i++) {
        if (arrKQ[i].DIEM >= 0) {
            tongDiem += arrKQ[i].DIEM * arrKQ[i].STC;
            tongTC += arrKQ[i].STC;
        }
    }
    gpa = (tongTC == 0) ? 0 : (tongDiem / tongTC);
}

// Kiểm tra có ít nhất 1 sinh viên trong lớp tham gia (đăng ký hợp lệ) môn học này hay không
inline bool lopCoSinhVienThamGiaMon(const Lop &lop, const string &maMH, DS_LTC &dsltc) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP && dsltc.nodes[i]->MAMH == maMH) {
            for (PTRDK p = dsltc.nodes[i]->dssvdk; p != NULL; p = p->next) {
                if (!p->dk.HUYDK) {
                    if (!p->dk.MALOP.empty()) {
                        if (p->dk.MALOP == lop.MALOP) return true;
                    } else if (timKiemSinhVienTrongLop(lop.dssv, p->dk.MASV) != NULL) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Tìm kiếm Lớp Tín Chỉ theo đúng 4 tham số: Niên khóa, Học kỳ, Mã môn học, Nhóm (Mục i, j)
inline int timKiemLTCTheoThongSo(DS_LTC &dsltc, const string &nienKhoa, int hocKy, const string &maMH, int nhom) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL && !dsltc.nodes[i]->HUYLOP) {
            if (dsltc.nodes[i]->NIENKHOA == nienKhoa &&
                dsltc.nodes[i]->HOCKY == hocKy &&
                dsltc.nodes[i]->MAMH == maMH &&
                dsltc.nodes[i]->NHOM == nhom) {
                return i;
            }
        }
    }
    return -1;
}

// Tìm kiếm con trỏ Sinh Viên trên toàn trường (quét qua tất cả các Lớp, tuỳ chọn trả về MALOP)
inline Sinhvien* timSinhVienToanTruong(DS_LOP &dslop, const string &maSV, string *outMaLop = NULL) {
    for (int i = 0; i < dslop.n; i++) {
        PTRSV p = timKiemSinhVienTrongLop(dslop.nodes[i].dssv, maSV);
        if (p != NULL) {
            if (outMaLop != NULL) *outMaLop = dslop.nodes[i].MALOP;
            return &(p->sv);
        }
    }
    return NULL;
}

// Tìm nhanh Sinh Viên từ bản ghi Đăng Ký dựa vào MALOP đã cache (fallback quét toàn trường nếu chưa có)
inline Sinhvien* timSinhVienTheoDangKy(DS_LOP &dslop, Dangky &dk) {
    if (!dk.MALOP.empty()) {
        int idxLop = timKiemLop(dslop, dk.MALOP);
        if (idxLop != -1) {
            PTRSV p = timKiemSinhVienTrongLop(dslop.nodes[idxLop].dssv, dk.MASV);
            if (p != NULL) return &(p->sv);
        }
    }
    return timSinhVienToanTruong(dslop, dk.MASV, &dk.MALOP);
}

// Lấy danh sách SV đã đăng ký 1 LTC (Mục b, i, j), sắp xếp Alphabet theo Tên, Họ
inline int layDanhSachSVDangKyLTC(Loptinchi* ltc, DS_LOP &dslop, SinhVienDiemLTC arr[], int maxSV, bool layCaDaHuy = false) {
    if (ltc == NULL) return 0;
    int count = 0;
    for (PTRDK p = ltc->dssvdk; p != NULL && count < maxSV; p = p->next) {
        if (layCaDaHuy || !p->dk.HUYDK) {
            arr[count].MASV = p->dk.MASV;
            arr[count].DIEM = p->dk.DIEM;
            arr[count].HUYDK = p->dk.HUYDK;
            Sinhvien* sv = timSinhVienTheoDangKy(dslop, p->dk);
            if (sv != NULL) {
                arr[count].HO = sv->HO;
                arr[count].TEN = sv->TEN;
            } else {
                arr[count].HO = "";
                arr[count].TEN = "";
            }
            count++;
        }
    }
    // Sắp xếp tăng dần theo Tên, nếu trùng tên sắp theo Họ bằng QuickSort O(M log M)
    if (count > 1) {
        quickSort(arr, 0, count - 1, [](const SinhVienDiemLTC &a, const SinhVienDiemLTC &b) {
            if (a.TEN != b.TEN) return a.TEN < b.TEN;
            return a.HO < b.HO;
        });
    }
    return count;
}

// Thống kê Điểm TB kết thúc khóa học của 1 Lớp theo số tín chỉ (Mục k)
inline int layDiemTBKhoaHocCuaLop(DS_LOP &dslop, int indexLop, DS_LTC &dsltc, treeMH dsmh, SinhVienDiemTBKhoaHoc arr[], int maxSV) {
    if (indexLop < 0 || indexLop >= dslop.n) return 0;
    int count = 0;
    for (PTRSV p = dslop.nodes[indexLop].dssv; p != NULL && count < maxSV; p = p->next) {
        arr[count].MASV = p->sv.MASV;
        arr[count].HO = p->sv.HO;
        arr[count].TEN = p->sv.TEN;
        
        KetQuaHocTap arrKQ[500];
        int soMon = 0, tongTC = 0;
        float gpa = 0.0f;
        tinhBangDiemCaNhan(p->sv.MASV, dsltc, dsmh, arrKQ, soMon, gpa, tongTC);
        arr[count].DIEMTB = gpa;
        arr[count].TONGTC = tongTC;
        count++;
    }
    // Sắp xếp tăng dần theo Tên, nếu trùng tên sắp theo Họ
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (arr[i].TEN > arr[j].TEN || (arr[i].TEN == arr[j].TEN && arr[i].HO > arr[j].HO)) {
                SinhVienDiemTBKhoaHoc temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    return count;
}

// ========================================================
// 6. NHÓM XỬ LÝ FILE (GHI / ĐỌC)
// ========================================================

// Đệ quy ghi node môn học ra file theo thứ tự NLR
inline void ghiNodeMonHoc(treeMH t, ofstream &fileOut) {
    if (t != NULL) {
        fileOut << t->mh.MAMH << ","
                << t->mh.TENMH << ","
                << t->mh.STC_LT << ","
                << t->mh.STC_TH << endl;
        ghiNodeMonHoc(t->left, fileOut);
        ghiNodeMonHoc(t->right, fileOut);
    }
}

// Ghi toàn bộ cây môn học ra file MonHoc.txt
inline void ghiFileMonHoc(treeMH t) {
    ofstream fileOut("MonHoc.txt");
    if (fileOut.is_open()) {
        ghiNodeMonHoc(t, fileOut);
        fileOut.close();
    }
}

// Hàm xóa khoảng trắng thừa và ký tự \r, \n ở 2 đầu chuỗi
inline string trimString(const string &str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Đọc toàn bộ danh sách môn học từ file MonHoc.txt vào cây BST
inline void docFileMonHoc(treeMH &t) {
    ifstream fileIn("MonHoc.txt");
    if (fileIn.is_open()) {
        string line;
        while (getline(fileIn, line)) {
            line = trimString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string mamh, tenmh, stc_lt_str, stc_th_str;
            if (getline(ss, mamh, ',') && getline(ss, tenmh, ',') &&
                getline(ss, stc_lt_str, ',') && getline(ss, stc_th_str)) {
                mamh = trimString(mamh);
                tenmh = trimString(tenmh);
                stc_lt_str = trimString(stc_lt_str);
                stc_th_str = trimString(stc_th_str);
                if (!mamh.empty()) {
                    try {
                        Monhoc mh;
                        mh.MAMH = mamh;
                        mh.TENMH = tenmh;
                        mh.STC_LT = stoi(stc_lt_str);
                        mh.STC_TH = stoi(stc_th_str);
                        insertMH(t, mh);
                    } catch(...) {}
                }
            }
        }
        fileIn.close();
    }
}

// Ghi danh sách Lớp và Sinh Viên ra Lop.txt và SinhVien.txt
inline void ghiFileLop(DS_LOP &dslop) {
    ofstream fileLop("Lop.txt");
    ofstream fileSV("SinhVien.txt");

    if (fileLop.is_open() && fileSV.is_open()) {
        for (int i = 0; i < dslop.n; i++) {
            fileLop << dslop.nodes[i].MALOP << "," << dslop.nodes[i].TENLOP << endl;
            PTRSV p = dslop.nodes[i].dssv;
            while (p != NULL) {
                fileSV << dslop.nodes[i].MALOP << ","
                       << p->sv.MASV << ","
                       << p->sv.HO << ","
                       << p->sv.TEN << ","
                       << p->sv.PHAI << ","
                       << p->sv.SODT << endl;
                p = p->next;
            }
        }
        fileLop.close();
        fileSV.close();
    }
}

// Đọc danh sách Lớp và Sinh Viên từ Lop.txt và SinhVien.txt
inline void docFileLop(DS_LOP &dslop) {
    ifstream fileLop("Lop.txt");
    if (fileLop.is_open()) {
        string line;
        while (getline(fileLop, line)) {
            line = trimString(line);
            if (line.empty()) continue;

            size_t comma = line.find(',');
            if (comma == string::npos) continue;

            string malop = trimString(line.substr(0, comma));
            string tenlop = trimString(line.substr(comma + 1));
            if (!malop.empty()) {
                Lop lopMoi;
                lopMoi.MALOP = malop;
                lopMoi.TENLOP = tenlop;
                lopMoi.dssv = NULL;
                insertLop(dslop, lopMoi);
            }
        }
        fileLop.close();
    }

    ifstream fileSV("SinhVien.txt");
    if (fileSV.is_open()) {
        string line;
        while (getline(fileSV, line)) {
            line = trimString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maLop, masv, ho, ten, phai, sodt;
            if (getline(ss, maLop, ',') && getline(ss, masv, ',') && getline(ss, ho, ',') &&
                getline(ss, ten, ',') && getline(ss, phai, ',') && getline(ss, sodt)) {
                maLop = trimString(maLop);
                masv = trimString(masv);
                ho = trimString(ho);
                ten = trimString(ten);
                phai = trimString(phai);
                sodt = trimString(sodt);

                if (!maLop.empty() && !masv.empty()) {
                    int index = timKiemLop(dslop, maLop);
                    if (index != -1) {
                        Sinhvien sv;
                        sv.MASV = masv;
                        sv.HO = ho;
                        sv.TEN = ten;
                        sv.PHAI = phai;
                        sv.SODT = sodt;
                        insertSinhVien(dslop.nodes[index], sv);
                    }
                }
            }
        }
        fileSV.close();
    }
}

// Ghi danh sách LTC và Đăng Ký ra LopTinChi.txt và DangKy.txt
inline void ghiFileLTC(DS_LTC &dsltc) {
    ofstream fileLTC("LopTinChi.txt");
    ofstream fileDK("DangKy.txt");

    if (fileLTC.is_open() && fileDK.is_open()) {
        for (int i = 0; i < dsltc.n; i++) {
            if (dsltc.nodes[i] != NULL) {
                fileLTC << dsltc.nodes[i]->MALOPTC << ","
                        << dsltc.nodes[i]->MAMH << ","
                        << dsltc.nodes[i]->NIENKHOA << ","
                        << dsltc.nodes[i]->HOCKY << ","
                        << dsltc.nodes[i]->NHOM << ","
                        << dsltc.nodes[i]->SOSVMIN << ","
                        << dsltc.nodes[i]->SOSVMAX << ","
                        << dsltc.nodes[i]->HUYLOP << ","
                        << (dsltc.nodes[i]->dangMo ? 1 : 0) << endl;

                PTRDK p = dsltc.nodes[i]->dssvdk;
                while (p != NULL) {
                    fileDK << dsltc.nodes[i]->MALOPTC << ","
                           << p->dk.MASV << ","
                           << p->dk.DIEM << ","
                           << p->dk.HUYDK << ","
                           << p->dk.MALOP << endl;
                    p = p->next;
                }
            }
        }
        fileLTC.close();
        fileDK.close();
    }
}

// Đọc danh sách LTC và Đăng Ký từ LopTinChi.txt và DangKy.txt
// Tham số pLop tuỳ chọn để tự động bổ sung MALOP từ DS_LOP cho file DangKy.txt cũ (4 cột)
inline void docFileLTC(DS_LTC &dsltc, DS_LOP *pLop = NULL) {
    dsltc.nextMaLTC = 1;
    ifstream fileLTC("LopTinChi.txt");
    if (fileLTC.is_open()) {
        string line;
        while (getline(fileLTC, line)) {
            line = trimString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maLTC_str, mamh, nienkhoa, hk_str, nhom_str, min_str, max_str, huy_str, dangMo_str;
            if (getline(ss, maLTC_str, ',') && getline(ss, mamh, ',') && getline(ss, nienkhoa, ',') &&
                getline(ss, hk_str, ',') && getline(ss, nhom_str, ',') && getline(ss, min_str, ',') &&
                getline(ss, max_str, ',') && getline(ss, huy_str, ',')) {
                if (getline(ss, dangMo_str)) {
                    dangMo_str = trimString(dangMo_str);
                }
                maLTC_str = trimString(maLTC_str);
                mamh = trimString(mamh);
                nienkhoa = trimString(nienkhoa);
                hk_str = trimString(hk_str);
                nhom_str = trimString(nhom_str);
                min_str = trimString(min_str);
                max_str = trimString(max_str);
                huy_str = trimString(huy_str);

                if (!maLTC_str.empty()) {
                    try {
                        Loptinchi ltc;
                        ltc.MALOPTC = stoi(maLTC_str);
                        ltc.MAMH = mamh;
                        ltc.NIENKHOA = nienkhoa;
                        ltc.HOCKY = stoi(hk_str);
                        ltc.NHOM = stoi(nhom_str);
                        ltc.SOSVMIN = stoi(min_str);
                        ltc.SOSVMAX = stoi(max_str);
                        ltc.HUYLOP = (huy_str == "1");
                        ltc.dangMo = dangMo_str.empty() ? !ltc.HUYLOP : (!ltc.HUYLOP && dangMo_str != "0");
                        ltc.dssvdk = NULL;
                        ltc.soSVDK = 0;

                        if (dsltc.n < MAXLTC) {
                            dsltc.nodes[dsltc.n] = new Loptinchi;
                            *dsltc.nodes[dsltc.n] = ltc;
                            dsltc.n++;
                            if (ltc.MALOPTC >= dsltc.nextMaLTC) {
                                dsltc.nextMaLTC = ltc.MALOPTC + 1;
                            }
                        }
                    } catch(...) {}
                }
            }
        }
        fileLTC.close();
    }

    ifstream fileDK("DangKy.txt");
    if (fileDK.is_open()) {
        string line;
        while (getline(fileDK, line)) {
            line = trimString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maLTC_str, masv, diem_str, huyDK_str, maLop_dk;
            if (getline(ss, maLTC_str, ',') && getline(ss, masv, ',') &&
                getline(ss, diem_str, ',') && getline(ss, huyDK_str, ',')) {
                if (getline(ss, maLop_dk)) {
                    maLop_dk = trimString(maLop_dk);
                }
                maLTC_str = trimString(maLTC_str);
                masv = trimString(masv);
                diem_str = trimString(diem_str);
                huyDK_str = trimString(huyDK_str);

                if (!maLTC_str.empty() && !masv.empty()) {
                    try {
                        int maLTC = stoi(maLTC_str);
                        Dangky dk;
                        dk.MASV = masv;
                        dk.DIEM = stof(diem_str);
                        dk.HUYDK = (huyDK_str == "1");
                        dk.MALOP = maLop_dk;
                        if (dk.MALOP.empty() && pLop != NULL) {
                            timSinhVienToanTruong(*pLop, dk.MASV, &dk.MALOP);
                        }

                        for (int i = 0; i < dsltc.n; i++) {
                            if (dsltc.nodes[i] != NULL && dsltc.nodes[i]->MALOPTC == maLTC) {
                                insertDangKy(*dsltc.nodes[i], dk);
                                break;
                            }
                        }
                    } catch(...) {}
                }
            }
        }
        fileDK.close();
    }
}

// Lưu toàn bộ dữ liệu hệ thống ra các file
inline void luuTatCaDuLieu(treeMH dsmh, DS_LOP &dslop, DS_LTC &dsltc) {
    ghiFileMonHoc(dsmh);
    ghiFileLop(dslop);
    ghiFileLTC(dsltc);
}

// ========================================================
// 7. NHÓM THUẬT TOÁN GIẢI PHÓNG BỘ NHỚ ĐỘNG (HEAP CLEANUP)
// ========================================================

// Giải phóng bộ nhớ Cây nhị phân tìm kiếm Môn học (Duyệt Hậu thứ tự LRN: Trái -> Phải -> Gốc)
inline void giaiPhongCayMH(treeMH &t) {
    if (t != NULL) {
        giaiPhongCayMH(t->left);
        giaiPhongCayMH(t->right);
        delete t;
        t = NULL;
    }
}

// Giải phóng danh sách liên kết đơn Sinh viên trong 1 lớp
inline void giaiPhongDSSV(PTRSV &First) {
    while (First != NULL) {
        PTRSV temp = First;
        First = First->next;
        delete temp;
    }
}

// Giải phóng toàn bộ danh sách sinh viên của tất cả các Lớp
inline void giaiPhongDSLop(DS_LOP &dslop) {
    for (int i = 0; i < dslop.n; i++) {
        giaiPhongDSSV(dslop.nodes[i].dssv);
    }
    dslop.n = 0;
}

// Giải phóng toàn bộ mảng con trỏ Lớp tín chỉ và các danh sách đăng ký đi kèm
inline void giaiPhongDSLTC(DS_LTC &dsltc) {
    for (int i = 0; i < dsltc.n; i++) {
        if (dsltc.nodes[i] != NULL) {
            giaiPhongDSDK(dsltc.nodes[i]->dssvdk);
            delete dsltc.nodes[i];
            dsltc.nodes[i] = NULL;
        }
    }
    dsltc.n = 0;
    dsltc.nextMaLTC = 1;
}

// Giải phóng toàn bộ tài nguyên bộ nhớ động của toàn bộ hệ thống
inline void giaiPhongToanBoHeThong(treeMH &dsmh, DS_LOP &dslop, DS_LTC &dsltc) {
    giaiPhongCayMH(dsmh);
    giaiPhongDSLop(dslop);
    giaiPhongDSLTC(dsltc);
}

// ==========================================
// 8. CÁC HÀM XỬ LÝ NGHIỆP VỤ HOÀN TÁC (UNDO ENGINE)
// Sử dụng Template Class StackUndo<T> từ model.h
// ==========================================

// Hoàn tác cho Môn học (Cây BST)
inline bool thucHienUndoMonHoc(treeMH &t, StackUndo<Monhoc> &undoStack, string &thongBao) {
    UndoActionType type;
    Monhoc oldVal, newVal;
    string extraId;
    if (!undoStack.pop(type, oldVal, newVal, extraId)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    if (type == UNDO_ADD) {
        if (xoaNodeMonHoc(t, newVal.MAMH)) {
            thongBao = "Da hoan tac: Xoa mon hoc vua them [" + newVal.MAMH + "]";
            return true;
        }
    } else if (type == UNDO_DELETE) {
        if (insertMH(t, oldVal)) {
            thongBao = "Da hoan tac: Khoi phuc mon hoc da xoa [" + oldVal.MAMH + "]";
            return true;
        }
    } else if (type == UNDO_EDIT) {
        treeMH node = timKiemMonHoc(t, newVal.MAMH);
        if (node != NULL) {
            node->mh = oldVal;
            thongBao = "Da hoan tac: Khoi phuc thong tin mon hoc [" + oldVal.MAMH + "]";
            return true;
        }
    }
    thongBao = "Loi khi thuc hien hoan tac mon hoc!";
    return false;
}

// Hoàn tác cho Lớp học (Mảng tuyến tính)
inline bool thucHienUndoLop(DS_LOP &dslop, StackUndo<Lop> &undoStack, string &thongBao) {
    UndoActionType type;
    Lop oldVal, newVal;
    string extraId;
    if (!undoStack.pop(type, oldVal, newVal, extraId)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    if (type == UNDO_ADD) {
        int idx = timKiemLop(dslop, newVal.MALOP);
        if (idx != -1 && xoaLop(dslop, idx)) {
            thongBao = "Da hoan tac: Xoa lop vua them [" + newVal.MALOP + "]";
            return true;
        }
    } else if (type == UNDO_DELETE) {
        if (insertLop(dslop, oldVal)) {
            thongBao = "Da hoan tac: Khoi phuc lop da xoa [" + oldVal.MALOP + "]";
            return true;
        }
    } else if (type == UNDO_EDIT) {
        int idx = timKiemLop(dslop, newVal.MALOP);
        if (idx != -1) {
            dslop.nodes[idx].TENLOP = oldVal.TENLOP;
            thongBao = "Da hoan tac: Khoi phuc ten lop [" + oldVal.MALOP + "]";
            return true;
        }
    }
    thongBao = "Loi khi thuc hien hoan tac lop!";
    return false;
}

// Hoàn tác cho Sinh viên (Danh sách liên kết đơn)
inline bool thucHienUndoSinhVien(DS_LOP &dslop, StackUndo<Sinhvien> &undoStack, string &thongBao) {
    UndoActionType type;
    Sinhvien oldVal, newVal;
    string maLop;
    if (!undoStack.pop(type, oldVal, newVal, maLop)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    int idxLop = timKiemLop(dslop, maLop);
    if (idxLop == -1) {
        thongBao = "Loi: Khong tim thay lop " + maLop;
        return false;
    }

    if (type == UNDO_ADD) {
        if (xoaSinhVienKhoiLop(dslop.nodes[idxLop], newVal.MASV)) {
            thongBao = "Da hoan tac: Xoa sinh vien vua them [" + newVal.MASV + "]";
            return true;
        }
    } else if (type == UNDO_DELETE) {
        insertSinhVien(dslop.nodes[idxLop], oldVal);
        thongBao = "Da hoan tac: Khoi phuc sinh vien da xoa [" + oldVal.MASV + "]";
        return true;
    } else if (type == UNDO_EDIT) {
        PTRSV p = dslop.nodes[idxLop].dssv;
        while (p != NULL) {
            if (p->sv.MASV == newVal.MASV || p->sv.MASV == oldVal.MASV) {
                bool doiHoTen = (p->sv.TEN != oldVal.TEN || p->sv.HO != oldVal.HO);
                p->sv = oldVal;
                if (doiHoTen) sapXepSinhVien(dslop.nodes[idxLop].dssv);
                thongBao = "Da hoan tac: Khoi phuc thong tin SV [" + oldVal.MASV + "]";
                return true;
            }
            p = p->next;
        }
    }
    thongBao = "Loi khi thuc hien hoan tac sinh vien!";
    return false;
}

// Hoàn tác cho Lớp tín chỉ (Mảng con trỏ)
inline bool thucHienUndoLTC(DS_LTC &dsltc, StackUndo<Loptinchi> &undoStack, string &thongBao) {
    UndoActionType type;
    Loptinchi oldVal, newVal;
    string extraId;
    if (!undoStack.pop(type, oldVal, newVal, extraId)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    if (type == UNDO_ADD) {
        int res = xoaLTC(dsltc, newVal.MALOPTC);
        if (res == 1) {
            thongBao = "Da hoan tac: Xoa LTC vua them [Ma LTC: " + to_string(newVal.MALOPTC) + "]";
            return true;
        }
        if (res == -1) {
            thongBao = "Khong the hoan tac xoa LTC [" + to_string(newVal.MALOPTC) + "] vi da co SV dang ky!";
            return false;
        }
    } else if (type == UNDO_DELETE) {
        int idx = timKiemLTC(dsltc, oldVal.MALOPTC, true);
        if (idx != -1) {
            dsltc.nodes[idx]->HUYLOP = false;
            dsltc.nodes[idx]->dangMo = oldVal.dangMo;
            thongBao = "Da hoan tac: Khoi phuc LTC da huy [Ma LTC: " + to_string(oldVal.MALOPTC) + "]";
            return true;
        }
        oldVal.dssvdk = NULL;
        oldVal.soSVDK = 0;
        if (insertLTC(dsltc, oldVal)) {
            thongBao = "Da hoan tac: Khoi phuc LTC da xoa [Ma LTC: " + to_string(oldVal.MALOPTC) + "]";
            return true;
        }
    } else if (type == UNDO_EDIT) {
        int idx = timKiemLTC(dsltc, newVal.MALOPTC);
        if (idx != -1 && dsltc.nodes[idx] != NULL) {
            PTRDK pDk = dsltc.nodes[idx]->dssvdk;
            int curSoSVDK = dsltc.nodes[idx]->soSVDK;
            *(dsltc.nodes[idx]) = oldVal;
            dsltc.nodes[idx]->dssvdk = pDk;
            dsltc.nodes[idx]->soSVDK = curSoSVDK;
            thongBao = "Da hoan tac: Khoi phuc thong tin LTC [Ma LTC: " + to_string(oldVal.MALOPTC) + "]";
            return true;
        }
    }
    thongBao = "Loi khi thuc hien hoan tac LTC!";
    return false;
}

// Hoàn tác cho Đăng ký tín chỉ (Danh sách liên kết đơn)
inline bool thucHienUndoDangKy(DS_LTC &dsltc, const string &maSV, StackUndo<Dangky> &undoStack, string &thongBao) {
    UndoActionType type;
    Dangky oldVal, newVal;
    string maLTCText;
    if (!undoStack.pop(type, oldVal, newVal, maLTCText)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    int maLTC = stoi(maLTCText);
    if (type == UNDO_ADD) {
        if (huyDangKyLTC(dsltc, maLTC, maSV) == 1) {
            thongBao = "Da hoan tac: Huy dang ky LTC [" + maLTCText + "]";
            return true;
        }
    } else if (type == UNDO_DELETE) {
        if (dangKyLTC(dsltc, maLTC, maSV, oldVal.MALOP) == 1) {
            thongBao = "Da hoan tac: Dang ky lai LTC [" + maLTCText + "]";
            return true;
        }
    }
    thongBao = "Loi khi thuc hien hoan tac dang ky!";
    return false;
}

// Hoàn tác cho Nhập điểm LTC
inline bool thucHienUndoNhapDiem(DS_LTC &dsltc, int maLopTC, StackUndo<SinhVienDiemLTC> &undoStack, string &thongBao) {
    UndoActionType type;
    SinhVienDiemLTC oldVal, newVal;
    string extraId;
    if (!undoStack.pop(type, oldVal, newVal, extraId)) {
        thongBao = "Khong co thao tac nao de hoan tac!";
        return false;
    }

    if (capNhatDiemSinhVien(dsltc, maLopTC, oldVal.MASV, oldVal.DIEM)) {
        thongBao = "Da hoan tac: Khoi phuc diem SV [" + oldVal.MASV + "] ve " + (oldVal.DIEM < 0 ? "Chua co" : to_string(oldVal.DIEM));
        return true;
    }
    thongBao = "Loi khi hoan tac diem sinh vien!";
    return false;
}

#endif // LOGIC_H

