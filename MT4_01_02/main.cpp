#include <Novice.h>
#include <cmath>
#include <cstring> 
#include <cstdlib>

const char kWindowTitle[] = "LE2B_23_マキノハルト_タイトル";

struct Vector3 {
    float x, y, z;
};

struct Matrix4x4 {
    float m[4][4];
};

constexpr float kPi = 3.14159265358979323846f;


float Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vector3 Cross(const Vector3& a, const Vector3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float Clamp(float v, float minV, float maxV) {
    if (v < minV) return minV;
    if (v > maxV) return maxV;
    return v;
}

Vector3 Normalize(const Vector3& v) {
    float len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len <= 1e-6f) {
        return { 0.0f, 0.0f, 0.0f };
    }
    float invLen = 1.0f / len;
    return { v.x * invLen, v.y * invLen, v.z * invLen };
}


Matrix4x4 MakeIdentity4x4() {
    Matrix4x4 result{};
    result.m[0][0] = 1.0f;
    result.m[1][1] = 1.0f;
    result.m[2][2] = 1.0f;
    result.m[3][3] = 1.0f;
    return result;
}


Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle) {
    Vector3 n = Normalize(axis);
    float x = n.x;
    float y = n.y;
    float z = n.z;

    float c = std::cos(angle);
    float s = std::sin(angle);
    float t = 1.0f - c;

    Matrix4x4 result{};

    result.m[0][0] = t * x * x + c;
    result.m[0][1] = t * x * y + z * s;
    result.m[0][2] = t * x * z - y * s;
    result.m[0][3] = 0.0f;

    result.m[1][0] = t * x * y - z * s;
    result.m[1][1] = t * y * y + c;
    result.m[1][2] = t * y * z + x * s;
    result.m[1][3] = 0.0f;

    result.m[2][0] = t * x * z + y * s;
    result.m[2][1] = t * y * z - x * s;
    result.m[2][2] = t * z * z + c;
    result.m[2][3] = 0.0f;

    result.m[3][0] = 0.0f;
    result.m[3][1] = 0.0f;
    result.m[3][2] = 0.0f;
    result.m[3][3] = 1.0f;

    return result;
}

Vector3 TransformNormal(const Vector3& v, const Matrix4x4& m) {
    return {
        v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
        v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
        v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]
    };
}

Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to) {
    const float kEps = 1e-6f;

    Vector3 f = Normalize(from);
    Vector3 t = Normalize(to);

    // ゼロベクトルが来たら安全に単位行列
    if (Dot(f, f) < kEps || Dot(t, t) < kEps) {
        return MakeIdentity4x4();
    }

    float d = Clamp(Dot(f, t), -1.0f, 1.0f);
    if (d > 1.0f - 1e-5f) {
        return MakeIdentity4x4();
    }

    if (d < -1.0f + 1e-5f) {
      
        Vector3 any = (std::fabs(f.z) < 0.9f) ? Vector3{ 0.0f, 0.0f, 1.0f }
        : Vector3{ 0.0f, 1.0f, 0.0f };
        Vector3 axis = Cross(f, any);
        return MakeRotateAxisAngle(axis, kPi);
    }

    Vector3 axis = Cross(f, t);
    float angle = std::acos(d);
    return MakeRotateAxisAngle(axis, angle);
}


void MatrixScreenPrintf(int x, int y, const Matrix4x4& m, const char* label) {
    Novice::ScreenPrintf(x, y, "%s", label);
    y += 20;
    Novice::ScreenPrintf(x, y, "%7.3f %7.3f %7.3f %7.3f", m.m[0][0], m.m[0][1], m.m[0][2], m.m[0][3]);
    y += 20;
    Novice::ScreenPrintf(x, y, "%7.3f %7.3f %7.3f %7.3f", m.m[1][0], m.m[1][1], m.m[1][2], m.m[1][3]);
    y += 20;
    Novice::ScreenPrintf(x, y, "%7.3f %7.3f %7.3f %7.3f", m.m[2][0], m.m[2][1], m.m[2][2], m.m[2][3]);
    y += 20;
    Novice::ScreenPrintf(x, y, "%7.3f %7.3f %7.3f %7.3f", m.m[3][0], m.m[3][1], m.m[3][2], m.m[3][3]);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, 1280, 720);

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // ウィンドウの×ボタンが押されるまでループ
    while (Novice::ProcessMessage() == 0) {
        // フレームの開始
        Novice::BeginFrame();

        // キー入力を受け取る
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        Vector3 from0 = Normalize(Vector3{ 1.0f, 0.7f, 0.5f });
        Vector3 to0 = Vector3{ -from0.x, -from0.y, -from0.z };

        Vector3 from1 = Normalize(Vector3{ -0.6f, 0.9f, 0.2f });
        Vector3 to1 = Normalize(Vector3{ 0.4f, 0.7f, -0.5f });

        Matrix4x4 rotateMatrix0 = DirectionToDirection(
            Normalize(Vector3{ 1.0f, 0.0f, 0.0f }),
            Normalize(Vector3{ -1.0f, 0.0f, 0.0f })
        );
        Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);
        Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

        const int kRowHeight = 20;
        MatrixScreenPrintf(0, 0, rotateMatrix0, "rotateMatrix0");
        MatrixScreenPrintf(0, kRowHeight * 5, rotateMatrix1, "rotateMatrix1");
        MatrixScreenPrintf(0, kRowHeight * 10, rotateMatrix2, "rotateMatrix2");

        Vector3 check0 = TransformNormal(from0, rotateMatrix1);
        Vector3 check1 = TransformNormal(from1, rotateMatrix2);

        // フレームの終了
        Novice::EndFrame();

        // ESCキーが押されたらループを抜ける
        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    // ライブラリの終了
    Novice::Finalize();
    return 0;
}
