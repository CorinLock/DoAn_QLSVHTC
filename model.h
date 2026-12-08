#pragma once
#ifndef MODEL_H
#define MODEL_H

#include <string>

// ==========================================
// HẰNG SỐ TOÀN CỤC CỦA HỆ THỐNG
// ==========================================
const int MAXLOP = 10000;
const int MAXLTC = 10000;

// ==========================================
// 1. MÔN HỌC (CÂY NHỊ PHÂN TÌM KIẾM CÂN BẰNG - AVL)
// ==========================================
struct Monhoc {
    std::string MAMH;
    std::string TENMH;
    int STC_LT = 0;
    int STC_TH = 0;
};

struct nodeMH {
    Monhoc mh;
    nodeMH *left = NULL;
    nodeMH *right = NULL;
    int height = 1;
};
typedef nodeMH *treeMH;

// ==========================================
// 2. ĐĂNG KÝ (DANH SÁCH LIÊN KẾT ĐƠN)
// ==========================================
struct Dangky {
    std::string MASV;
    float DIEM = 0;
    bool HUYDK = false;
    std::string MALOP;
};

struct nodeDK {
    Dangky dk;
    nodeDK *next = NULL;
};
typedef nodeDK *PTRDK;

// ==========================================
// 3. LỚP TÍN CHỈ (MẢNG CON TRỎ)
// ==========================================
struct Loptinchi {
    int MALOPTC = 0;
    std::string MAMH;
    std::string NIENKHOA;
    int HOCKY = 0;
    int NHOM = 0;
    int SOSVMIN = 0;
    int SOSVMAX = 0;
    bool HUYLOP = false;
    PTRDK dssvdk = NULL;
    int soSVDK = 0;
    bool dangMo = true;
};

struct DS_LTC {
    Loptinchi *nodes[MAXLTC];
    int n = 0;
    int nextMaLTC = 1;

    DS_LTC() {
        for (int i = 0; i < MAXLTC; i++) {
            nodes[i] = NULL;
        }
    }
};

// ==========================================
// 4. SINH VIÊN (DANH SÁCH LIÊN KẾT ĐƠN)
// ==========================================
struct Sinhvien {
    std::string MASV;
    std::string HO;
    std::string TEN;
    std::string PHAI;
    std::string SODT;
};

struct nodeSV {
    Sinhvien sv;
    nodeSV *next = NULL;
};
typedef nodeSV *PTRSV;

// ==========================================
// 5. LỚP (MẢNG TUYẾN TÍNH)
// ==========================================
struct Lop {
    std::string MALOP;
    std::string TENLOP;
    PTRSV dssv = NULL;
    int soSV = 0;
};

struct DS_LOP {
    Lop nodes[MAXLOP];
    int n = 0;
};

// ==========================================
// 6. KẾT QUẢ HỌC TẬP (BẢNG ĐIỂM BÁO CÁO)
// ==========================================
struct KetQuaHocTap {
    std::string MAMH;
    std::string TENMH;
    int STC = 0;
    float DIEM = 0;
};

// Dùng cho mục b, i và j: Bảng điểm và Danh sách sinh viên đăng ký LTC
struct SinhVienDiemLTC {
    std::string MASV;
    std::string HO;
    std::string TEN;
    float DIEM = -1;
    bool HUYDK = false;
};

// Dùng cho mục k: Thống kê Điểm TB kết thúc khóa học của 1 lớp (STT, MASV, HO, TEN, Điểm TB)
struct SinhVienDiemTBKhoaHoc {
    std::string MASV;
    std::string HO;
    std::string TEN;
    float DIEMTB = 0;
    int TONGTC = 0;
};

// ==========================================
// 7. CẤU TRÚC GENERIC CHO TÍNH NĂNG HOÀN TÁC (UNDO STACK)
// Dùng Template Class để tái sử dụng cho mọi kiểu dữ liệu (Monhoc, Lop, Sinhvien, Loptinchi, Dangky...)
// Tuân thủ 100% chuẩn CTDL&GT (Không dùng STL vector/stack, dùng Danh sách liên kết tự cài đặt)
// ==========================================
enum UndoActionType {
    UNDO_ADD,     // Thao tác vừa thực hiện: THÊM   -> Khi Undo: XÓA phần tử vừa thêm
    UNDO_DELETE,  // Thao tác vừa thực hiện: XÓA    -> Khi Undo: THÊM LẠI phần tử đã xóa
    UNDO_EDIT     // Thao tác vừa thực hiện: SỬA    -> Khi Undo: CẬP NHẬT LẠI dữ liệu cũ
};

template <typename T>
class StackUndo {
private:
    struct NodeUndo {
        UndoActionType type;
        T oldData;          // Dữ liệu ban đầu (dùng khi DELETE và EDIT)
        T newData;          // Dữ liệu mới (dùng khi ADD và EDIT)
        std::string extraId;// Thông tin phụ nếu cần (vd: Mã lớp chứa sinh viên, Mã LTC)
        NodeUndo* next;

        NodeUndo(UndoActionType t, const T& oldVal, const T& newVal, const std::string& id = "")
            : type(t), oldData(oldVal), newData(newVal), extraId(id), next(nullptr) {}
    };

    NodeUndo* topNode;
    int count;
    static const int MAX_UNDO = 100; // Giới hạn tối đa 100 bước hoàn tác để quản lý bộ nhớ an toàn

public:
    StackUndo() : topNode(nullptr), count(0) {}

    ~StackUndo() {
        clear();
    }

    bool empty() const {
        return topNode == nullptr;
    }

    int size() const {
        return count;
    }

    void pushAdd(const T& addedItem, const std::string& extraId = "") {
        push(UNDO_ADD, T(), addedItem, extraId);
    }

    void pushDelete(const T& deletedItem, const std::string& extraId = "") {
        push(UNDO_DELETE, deletedItem, T(), extraId);
    }

    void pushEdit(const T& oldItem, const T& newItem, const std::string& extraId = "") {
        push(UNDO_EDIT, oldItem, newItem, extraId);
    }

    void push(UndoActionType type, const T& oldVal, const T& newVal, const std::string& extraId = "") {
        NodeUndo* newNode = new NodeUndo(type, oldVal, newVal, extraId);
        newNode->next = topNode;
        topNode = newNode;
        count++;

        // Nếu vượt quá MAX_UNDO, giải phóng node đáy cùng (LIFO bảo toàn 100 thao tác gần nhất)
        if (count > MAX_UNDO) {
            NodeUndo* curr = topNode;
            while (curr->next && curr->next->next) {
                curr = curr->next;
            }
            if (curr->next) {
                delete curr->next;
                curr->next = nullptr;
                count--;
            }
        }
    }

    bool pop(UndoActionType& type, T& oldVal, T& newVal, std::string& extraId) {
        if (empty()) return false;
        NodeUndo* temp = topNode;
        type = temp->type;
        oldVal = temp->oldData;
        newVal = temp->newData;
        extraId = temp->extraId;

        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    void clear() {
        while (topNode != nullptr) {
            NodeUndo* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
        count = 0;
    }
};

#endif // MODEL_H

