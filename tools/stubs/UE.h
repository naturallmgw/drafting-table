// A hand-written model of the parts of the Unreal Engine 5 API that Drafting Table's lessons use.
// tools/check.py compiles lesson code against it with g++ so typos, wrong types and API misuse
// show up. It declares, it doesn't implement: nothing here runs, and it is NOT the real engine.
// Every engine #include in a lesson is replaced by this one file.
#pragma once
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <functional>
#include <initializer_list>
#include <limits>
#include <type_traits>
#include <algorithm>
#include <type_traits>
#include <utility>

// ---------- basics ----------
using int8 = int8_t; using int16 = int16_t; using int32 = int32_t; using int64 = int64_t;
using uint8 = uint8_t; using uint16 = uint16_t; using uint32 = uint32_t; using uint64 = uint64_t;
using TCHAR = char; using ANSICHAR = char;
#define TEXT(x) x
#define MYGAME_API
#define LEVELCHECKS_API
#define FORCEINLINE inline
#define UCLASS(...)
#define USTRUCT(...)
#define UENUM(...)
#define UINTERFACE(...)
#define UPROPERTY(...)
#define UFUNCTION(...)
#define UMETA(...)
#define UPARAM(...)
#define GENERATED_UCLASS_BODY() public:
#define ENUM_CLASS_FLAGS(E)
#define INDEX_NONE (-1)
#define UE_ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define LOCTEXT_NAMESPACE_DUMMY
#define LOCTEXT(k, t) FText::FromString(t)
#define NSLOCTEXT(n, k, t) FText::FromString(t)
#define IMPLEMENT_PRIMARY_GAME_MODULE(a, b, c)
#define IMPLEMENT_MODULE(a, b)
#define SMALL_NUMBER (1.e-8f)
#define KINDA_SMALL_NUMBER (1.e-4f)
#define BIG_NUMBER (3.4e+38f)
#define UE_PI (3.1415926535897932f)
#define PI UE_PI
#define WITH_EDITOR 1
#define WITH_EDITORONLY_DATA 1
#define WITH_DEV_AUTOMATION_TESTS 1
#define UE_BUILD_SHIPPING 0
#define TRACE_CPUPROFILER_EVENT_SCOPE(x)
#define SCOPE_CYCLE_COUNTER(x)
#define QUICK_SCOPE_CYCLE_COUNTER(x)
#define DECLARE_CYCLE_STAT(a, b, c)
#define DECLARE_STATS_GROUP(a, b, c)

void UE_CheckFmt(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
#define check(x) ((void)(x))
#define checkf(x, fmt, ...) ((void)(x), UE_CheckFmt(fmt, ##__VA_ARGS__))
#define verify(x) ((void)(x))
#define ensure(x) (!!(x))
#define ensureMsgf(x, fmt, ...) ((!!(x)) || (UE_CheckFmt(fmt, ##__VA_ARGS__), false))
#define ensureAlways(x) (!!(x))
#define unimplemented() ((void)0)
#define checkNoEntry() ((void)0)

class UObject; class UClass; class UScriptStruct; class UWorld; class AActor; class APawn; class AController;
class APlayerController; class UActorComponent; class USceneComponent; class UPrimitiveComponent; class UDamageType;
class UInputComponent; class UGameInstance; class ULevel; class UTexture2D; class USoundBase; class UMaterialInterface;
class UParticleSystem; class UNiagaraSystem; class UStaticMesh; class USkeletalMesh; class UAnimMontage; class UAnimInstance;
class UPhysicalMaterial; class AHUD; class APlayerState; class AGameStateBase; class AGameModeBase; class UUserWidget;

template <typename T> class TArray;
struct UFunction_Fwd; struct FKey_Fwd;
// ---------- strings ----------
class FString { public: friend FString operator/(const FString& A, const TCHAR* B); friend FString operator/(const FString& A, const FString& B); private:
public:
    std::string S;
    FString() {}
    FString(const char* s) : S(s ? s : "") {}
    FString(const std::string& s) : S(s) {}
    const TCHAR* operator*() const { return S.c_str(); }
    int32 Len() const { return (int32)S.size(); }
    bool IsEmpty() const { return S.empty(); }
    FString operator+(const FString& o) const { return FString(S + o.S); }
    FString operator+(const TCHAR* o) const { return FString(S + o); }
    friend FString operator+(const TCHAR* a, const FString& b) { return FString(std::string(a) + b.S); }
    FString& operator+=(const FString& o) { S += o.S; return *this; }
    FString& operator+=(const TCHAR* o) { S += o; return *this; }
    FString& operator+=(TCHAR c) { S += c; return *this; }
    bool operator==(const FString& o) const { return S == o.S; }
    bool operator!=(const FString& o) const { return S != o.S; }
    bool operator<(const FString& o) const { return S < o.S; }
    TCHAR& operator[](int32 i) { return S[i]; }
    const TCHAR& operator[](int32 i) const { return S[i]; }
    static FString Printf(const TCHAR* fmt, ...) __attribute__((format(printf, 1, 2)));
    static FString FromInt(int32 n);
    static FString SanitizeFloat(double d, int32 MinDigits = 1);
    static FString Join(const class TArrayStringView& a, const TCHAR* sep);
    bool Contains(const FString& s) const;
    bool StartsWith(const FString& s) const;
    bool EndsWith(const FString& s) const;
    bool Equals(const FString& s, int Case = 0) const;
    FString ToUpper() const; FString ToLower() const;
    FString Left(int32 n) const; FString Right(int32 n) const; FString Mid(int32 a, int32 n = 0x7fffffff) const;
    FString TrimStartAndEnd() const;
    FString Replace(const TCHAR* a, const TCHAR* b) const;
    int32 Find(const FString& s) const;
    bool Split(const FString& sep, FString* L, FString* R) const;
    void ParseIntoArray(TArray<FString>& Out, const TCHAR* Sep, bool CullEmpty = true) const;
    bool IsNumeric() const;
    void Empty() { S.clear(); }
    void AppendChar(TCHAR c) { S += c; }
    void Append(const FString& o) { S += o.S; }
};
namespace ESearchCase { enum Type { CaseSensitive, IgnoreCase }; }
inline uint32 GetTypeHash(const FString& s) { return (uint32)std::hash<std::string>{}(s.S); }

class FName {
public:
    std::string S;
    FName() {}
    FName(const char* s) : S(s ? s : "") {}
    FName(const FString& s) : S(s.S) {}
    FString ToString() const { return FString(S); }
    bool operator==(const FName& o) const { return S == o.S; }
    bool operator!=(const FName& o) const { return S != o.S; }
    bool operator<(const FName& o) const { return S < o.S; }
    bool IsNone() const { return S.empty(); }
    bool LexicalLess(const FName& o) const { return S < o.S; }
    bool FastLess(const FName& o) const { return S < o.S; }
    int32 Compare(const FName& o) const { return S.compare(o.S); }
};
#define NAME_None FName()
inline uint32 GetTypeHash(const FName& n) { return (uint32)std::hash<std::string>{}(n.S); }

class FText {
public:
    FString S;
    static FText FromString(const FString& s);
    static FText FromName(const FName& n);
    static FText AsNumber(int32 n);
    static FText AsNumber(float n);
    static FText AsPercent(float n);
    template <typename... A> static FText Format(FText Pattern, A&&... a) { return Pattern; }
    static FText FromStringTable(const class FName& TableId, const FString& Key);
    static FText AsNumber(double n); static FText AsNumber(int64 n); static FText AsTimespan(const struct FTimespan& t);
    bool EqualTo(const FText& o) const { return S.S == o.S.S; } bool IdenticalTo(const FText& o) const { return S.S == o.S.S; } int32 CompareTo(const FText& o) const { return S.S.compare(o.S.S); }
    static FText GetEmpty();
    const FString& ToString() const { return S; }
    bool IsEmpty() const { return S.IsEmpty(); }
};
#define INVTEXT(t) FText::FromString(t)
inline int32 FCString_Atoi(const TCHAR* s) { return std::atoi(s); }
struct FCString { static int32 Atoi(const TCHAR* s); static float Atof(const TCHAR* s); };

// ---------- containers ----------
template <typename T> class TArray {
public:
    std::vector<T> V;
    TArray() {}
    TArray(std::initializer_list<T> l) : V(l) {}
    int32 Num() const { return (int32)V.size(); }
    bool IsEmpty() const { return V.empty(); }
    int32 Add(const T& x) { V.push_back(x); return Num() - 1; }
    int32 Add(T&& x) { V.push_back(std::move(x)); return Num() - 1; }
    template <typename... A> int32 Emplace(A&&... a) { V.emplace_back(std::forward<A>(a)...); return Num() - 1; }
    int32 AddDefaulted(int32 n = 1) { V.resize(V.size() + n); return Num() - n; }
    T& AddDefaulted_GetRef() { V.emplace_back(); return V.back(); }
    template <typename... A> T& Emplace_GetRef(A&&... a) { V.emplace_back(std::forward<A>(a)...); return V.back(); }
    int32 AddUnique(const T& x);
    void Append(const TArray& o) { V.insert(V.end(), o.V.begin(), o.V.end()); }
    void Insert(const T& x, int32 i);
    int32 Remove(const T& x);
    int32 RemoveSingle(const T& x);
    void RemoveAt(int32 i, int32 n = 1, bool Shrink = true);
    void RemoveAtSwap(int32 i, int32 n = 1, bool Shrink = true);
    template <typename P> int32 RemoveAll(P p) { auto n = V.size(); V.erase(std::remove_if(V.begin(), V.end(), p), V.end()); return (int32)(n - V.size()); }
    void Empty(int32 Slack = 0) { V.clear(); }
    void Reset(int32 n = 0) { V.clear(); }
    void Reserve(int32 n) { V.reserve(n); }
    void SetNum(int32 n) { V.resize(n); }
    void Init(const T& x, int32 n) { V.assign(n, x); }
    bool Contains(const T& x) const;
    int32 Find(const T& x) const;
    bool Find(const T& x, int32& Index) const;
    template <typename P> T* FindByPredicate(P p) { for (auto& x : V) if (p(x)) return &x; return nullptr; }
    template <typename P> const T* FindByPredicate(P p) const { for (auto& x : V) if (p(x)) return &x; return nullptr; }
    template <typename P> TArray FilterByPredicate(P p) const { TArray o; for (auto& x : V) if (p(x)) o.V.push_back(x); return o; }
    template <typename P> int32 IndexOfByPredicate(P p) const { for (size_t i = 0; i < V.size(); ++i) if (p(V[i])) return (int32)i; return -1; }
    template <typename P> bool ContainsByPredicate(P p) const { for (auto& x : V) if (p(x)) return true; return false; }
    template <typename K> T* FindByKey(const K& k);
    void Sort();
    template <typename P> void Sort(P p) { std::sort(V.begin(), V.end(), p); }
    template <typename P> void StableSort(P p) { std::stable_sort(V.begin(), V.end(), p); }
    void Swap(int32 a, int32 b);
    T Pop(bool Shrink = true);
    void Push(const T& x) { V.push_back(x); }
    T& Last(int32 i = 0) { return V[V.size() - 1 - i]; }
    const T& Last(int32 i = 0) const { return V[V.size() - 1 - i]; }
    T& Top() { return V.back(); }
    bool IsValidIndex(int32 i) const { return i >= 0 && i < Num(); }
    T& operator[](int32 i) { return V[i]; }
    const T& operator[](int32 i) const { return V[i]; }
    T* GetData() { return V.data(); }
    typename std::vector<T>::iterator begin() { return V.begin(); }
    typename std::vector<T>::iterator end() { return V.end(); }
    typename std::vector<T>::const_iterator begin() const { return V.begin(); }
    typename std::vector<T>::const_iterator end() const { return V.end(); }
};
template <typename T, int N> class TInlineAllocator {};
class TArrayStringView { public: TArrayStringView(const TArray<FString>&); };

template <typename K, typename V> class TMap {
public:
    std::map<K, V> M;
    struct TPair { K Key; V Value; };
    int32 Num() const { return (int32)M.size(); }
    bool IsEmpty() const { return M.empty(); }
    V& Add(const K& k, const V& v) { return M[k] = v; }
    V& Add(const K& k) { return M[k]; }
    V& Emplace(const K& k, const V& v) { return M[k] = v; }
    V* Find(const K& k);
    const V* Find(const K& k) const;
    V& FindOrAdd(const K& k) { return M[k]; }
    V FindRef(const K& k) const;
    const V& FindChecked(const K& k) const;
    V& FindChecked(const K& k);
    const K* FindKey(const V& v) const;
    bool Contains(const K& k) const { return M.count(k) > 0; }
    int32 Remove(const K& k) { return (int32)M.erase(k); }
    bool RemoveAndCopyValue(const K& k, V& Out);
    void Empty() { M.clear(); }
    void Reset() { M.clear(); }
    int32 GetKeys(TArray<K>& Out) const;
    void GenerateValueArray(TArray<V>& Out) const;
    void GenerateKeyArray(TArray<K>& Out) const;
    template <typename P> void KeySort(P p);
    template <typename P> void ValueSort(P p);
    V& operator[](const K& k) { return M[k]; }
    struct It { typename std::map<K, V>::iterator I; TPair P; TPair& operator*(); It& operator++(); bool operator!=(const It& o) const { return I != o.I; } };
    struct CIt { typename std::map<K, V>::const_iterator I; TPair P; const TPair& operator*(); CIt& operator++(); bool operator!=(const CIt& o) const { return I != o.I; } };
    It begin(); It end(); CIt begin() const; CIt end() const;
};

template <typename T> class TSet {
public:
    std::set<T> S;
    int32 Num() const { return (int32)S.size(); }
    void Add(const T& x, bool* bIsAlreadyInSet = nullptr) { bool n = S.insert(x).second; if (bIsAlreadyInSet) *bIsAlreadyInSet = !n; }
    bool Contains(const T& x) const { return S.count(x) > 0; }
    int32 Remove(const T& x) { return (int32)S.erase(x); }
    void Empty() { S.clear(); }
    void Reset() { S.clear(); }
    TArray<T> Array() const;
    TSet Intersect(const TSet& o) const;
    TSet Union(const TSet& o) const;
    TSet Difference(const TSet& o) const;
    bool Includes(const TSet& o) const;
    typename std::set<T>::const_iterator begin() const { return S.begin(); }
    typename std::set<T>::const_iterator end() const { return S.end(); }
};

template <typename A, typename B> struct TTuple { A Key; B Value; };
template <typename A, typename B> TTuple<A, B> MakeTuple(A a, B b) { return {a, b}; }
template <typename T> class TOptional {
public:
    bool bSet = false; T Val{};
    TOptional() {} TOptional(const T& v) : bSet(true), Val(v) {}
    bool IsSet() const { return bSet; } const T& GetValue() const { return Val; } T Get(const T& d) const { return bSet ? Val : d; }
    void Reset() { bSet = false; } explicit operator bool() const { return bSet; } const T* operator->() const { return &Val; }
};
template <typename T> class TFunction;
template <typename R, typename... A> class TFunction<R(A...)> {
public: std::function<R(A...)> F; TFunction() {} template <typename L> TFunction(L l) : F(l) {} R operator()(A... a) const { return F(a...); } explicit operator bool() const { return (bool)F; }
};
template <typename T> class TFunctionRef;
template <typename R, typename... A> class TFunctionRef<R(A...)> { public: template <typename L> TFunctionRef(L l); R operator()(A... a) const; };
namespace Algo {
    template <typename C> void Sort(C& c);
    template <typename C, typename P> void Sort(C& c, P p);
    template <typename C, typename P> void SortBy(C& c, P p);
    template <typename C, typename P> auto* FindByPredicate(C& c, P p);
    template <typename C, typename P> int32 CountIf(const C& c, P p);
    template <typename C, typename P> bool AnyOf(const C& c, P p);
    template <typename C, typename P> bool AllOf(const C& c, P p);
    template <typename C, typename O, typename P> void Transform(const C& c, O& o, P p);
    template <typename C> void Reverse(C& c);
    template <typename C, typename T> int32 Accumulate(const C& c, T init);
}

// ---------- smart pointers ----------
template <typename T> inline void Swap(T& A, T& B) { T Tmp = static_cast<T&&>(A); A = static_cast<T&&>(B); B = static_cast<T&&>(Tmp); }
template <typename T> class TSharedRef; template <typename T> class TSharedPtr { public: std::shared_ptr<T> P; TSharedRef<T> ToSharedRef() const; TSharedPtr() {} TSharedPtr(std::shared_ptr<T> p) : P(p) {} T* operator->() const { return P.get(); } T& operator*() const { return *P; } bool IsValid() const { return (bool)P; } explicit operator bool() const { return (bool)P; } T* Get() const { return P.get(); } void Reset() { P.reset(); } };
template <typename T> class TSharedRef { public: std::shared_ptr<T> P; TSharedRef(std::shared_ptr<T> p) : P(p) {} T* operator->() const { return P.get(); } T& Get() const { return *P; } operator TSharedPtr<T>() const { return TSharedPtr<T>(P); } };
template <typename T> class TWeakPtr { public: std::weak_ptr<T> P; TWeakPtr() {} TWeakPtr(const TSharedPtr<T>& s) : P(s.P) {} TSharedPtr<T> Pin() const { return TSharedPtr<T>(P.lock()); } bool IsValid() const { return !P.expired(); } };
template <typename T> class TUniquePtr { public: std::unique_ptr<T> P; TUniquePtr() {} TUniquePtr(std::unique_ptr<T> p) : P(std::move(p)) {} T* operator->() const { return P.get(); } T& operator*() const { return *P; } T* Get() const { return P.get(); } bool IsValid() const { return (bool)P; } explicit operator bool() const { return (bool)P; } void Reset() { P.reset(); } };
template <typename T, typename... A> TSharedRef<T> MakeShared(A&&... a) { return TSharedRef<T>(std::make_shared<T>(std::forward<A>(a)...)); }
template <typename T, typename... A> TUniquePtr<T> MakeUnique(A&&... a) { return TUniquePtr<T>(std::make_unique<T>(std::forward<A>(a)...)); }
template <typename T> class TSharedFromThis { public: TSharedRef<T> AsShared(); };

// ---------- maths ----------
struct FRotator; struct FQuat; struct FVector2D_Fwd;
struct FVector {
    double X = 0, Y = 0, Z = 0;
    FVector() {} FVector(double x, double y, double z) : X(x), Y(y), Z(z) {} explicit FVector(double v) : X(v), Y(v), Z(v) {}
    static const FVector ZeroVector, OneVector, UpVector, DownVector, ForwardVector, BackwardVector, RightVector, LeftVector;
    FVector operator+(const FVector& o) const { return {X + o.X, Y + o.Y, Z + o.Z}; }
    FVector operator-(const FVector& o) const { return {X - o.X, Y - o.Y, Z - o.Z}; }
    FVector operator-() const { return {-X, -Y, -Z}; }
    FVector operator*(double s) const { return {X * s, Y * s, Z * s}; }
    FVector operator*(const FVector& o) const { return {X * o.X, Y * o.Y, Z * o.Z}; }
    FVector operator/(double s) const { return {X / s, Y / s, Z / s}; }
    friend FVector operator*(double s, const FVector& v) { return v * s; }
    FVector& operator+=(const FVector& o) { X += o.X; Y += o.Y; Z += o.Z; return *this; }
    FVector& operator-=(const FVector& o) { X -= o.X; Y -= o.Y; Z -= o.Z; return *this; }
    FVector& operator*=(double s) { X *= s; Y *= s; Z *= s; return *this; }
    bool operator==(const FVector& o) const { return X == o.X && Y == o.Y && Z == o.Z; }
    bool operator!=(const FVector& o) const { return !(*this == o); }
    double operator|(const FVector& o) const { return X * o.X + Y * o.Y + Z * o.Z; }
    FVector operator^(const FVector& o) const;
    double Size() const; double SizeSquared() const; double Size2D() const; double SizeSquared2D() const; double Length() const;
    FVector GetSafeNormal(double Tol = 1e-8, const FVector& R = FVector()) const; FVector GetSafeNormal2D(double Tol = 1e-8) const;
    FVector GetClampedToMaxSize(double M) const; FVector GetUnsafeNormal() const;
    bool Normalize(double Tol = 1e-8); bool IsNearlyZero(double Tol = 1e-4) const; bool IsZero() const;
    FRotator Rotation() const; FRotator ToOrientationRotator() const; FQuat ToOrientationQuat() const;
    FVector RotateAngleAxis(double Deg, const FVector& Axis) const;

    static double Dist(const FVector& a, const FVector& b); static double DistSquared(const FVector& a, const FVector& b); static double DistSquared2D(const FVector& a, const FVector& b); static double Dist2D(const FVector& a, const FVector& b);
    static double DotProduct(const FVector& a, const FVector& b);
    static FVector CrossProduct(const FVector& a, const FVector& b); static FVector VectorPlaneProject(const FVector& v, const FVector& n);
    static FVector Reflect(const FVector& v, const FVector& n) { return v - n * (2 * (v | n)); }
    FString ToString() const;
};

struct FVector2D { double X = 0, Y = 0; FVector2D() {} FVector2D(double x, double y) : X(x), Y(y) {} static const FVector2D ZeroVector; static const FVector2D UnitVector;
    FVector2D operator*(double s) const { return {X * s, Y * s}; } FVector2D operator+(const FVector2D& o) const { return {X + o.X, Y + o.Y}; } FVector2D operator-(const FVector2D& o) const { return {X - o.X, Y - o.Y}; }
    double Size() const; bool IsNearlyZero(double Tol = 1e-4) const; FVector2D GetSafeNormal() const; };
struct FIntPoint { int32 X = 0, Y = 0; FIntPoint() {} FIntPoint(int32 x, int32 y) : X(x), Y(y) {} bool operator==(const FIntPoint& o) const { return X == o.X && Y == o.Y; } bool operator<(const FIntPoint& o) const { return X < o.X || (X == o.X && Y < o.Y); } };
inline uint32 GetTypeHash(const FIntPoint& p) { return (uint32)(p.X * 73856093 ^ p.Y * 19349663); }
struct FIntVector { int32 X = 0, Y = 0, Z = 0; FIntVector() {} FIntVector(int32 x, int32 y, int32 z) : X(x), Y(y), Z(z) {} };
struct FRotator {
    double Pitch = 0, Yaw = 0, Roll = 0;
    FRotator() {} FRotator(double p, double y, double r) : Pitch(p), Yaw(y), Roll(r) {}
    static const FRotator ZeroRotator;
    FRotator operator+(const FRotator& o) const { return {Pitch + o.Pitch, Yaw + o.Yaw, Roll + o.Roll}; }
    FRotator operator-(const FRotator& o) const { return {Pitch - o.Pitch, Yaw - o.Yaw, Roll - o.Roll}; }
    FRotator operator*(double s) const { return {Pitch * s, Yaw * s, Roll * s}; }
    FRotator& operator+=(const FRotator& o) { Pitch += o.Pitch; Yaw += o.Yaw; Roll += o.Roll; return *this; }
    FVector Vector() const; FQuat Quaternion() const; FRotator GetNormalized() const; void Normalize();
    FVector RotateVector(const FVector& v) const; FVector UnrotateVector(const FVector& v) const;
    bool IsNearlyZero(double Tol = 1e-4) const; FRotator GetInverse() const;
    static double NormalizeAxis(double A); static double ClampAxis(double A);
};
struct FQuat { double X = 0, Y = 0, Z = 0, W = 1; FQuat() {} FQuat(const FVector& Axis, double Rad); static const FQuat Identity; FRotator Rotator() const; FVector RotateVector(const FVector& v) const; FVector GetForwardVector() const; FQuat operator*(const FQuat& o) const; static FQuat Slerp(const FQuat& a, const FQuat& b, double t); };
struct FTransform {
    FTransform() {} FTransform(const FRotator& R, const FVector& L, const FVector& S = FVector(1, 1, 1)); explicit FTransform(const FVector& L); FTransform(const FQuat& Q, const FVector& L, const FVector& S = FVector(1, 1, 1));
    static const FTransform Identity;
    FVector GetLocation() const; FRotator Rotator() const; FQuat GetRotation() const; FVector GetScale3D() const;
    void SetLocation(const FVector& v); void SetRotation(const FQuat& q); void SetScale3D(const FVector& v);
    FVector TransformPosition(const FVector& v) const; FVector InverseTransformPosition(const FVector& v) const;
    FVector TransformVector(const FVector& v) const; FVector InverseTransformVector(const FVector& v) const;
    FVector GetUnitAxis(int Axis) const;
    FTransform operator*(const FTransform& o) const;
};
namespace EAxis { enum Type { None, X, Y, Z }; }
struct FRotationMatrix { FRotationMatrix(const FRotator& R); FVector GetUnitAxis(EAxis::Type A) const; FVector GetScaledAxis(EAxis::Type A) const; static FRotator MakeFromX(const FVector& X); static FRotator MakeFromXZ(const FVector& X, const FVector& Z); FRotator Rotator() const; };
struct FColor { uint8 R = 0, G = 0, B = 0, A = 255; FColor() {} FColor(uint8 r, uint8 g, uint8 b, uint8 a = 255) : R(r), G(g), B(b), A(a) {}
    static const FColor White, Black, Red, Green, Blue, Yellow, Cyan, Magenta, Orange, Purple, Emerald, Silver, Turquoise; };
struct FLinearColor { float R = 0, G = 0, B = 0, A = 1; FLinearColor() {} FLinearColor(float r, float g, float b, float a = 1) : R(r), G(g), B(b), A(a) {}
    FLinearColor(const FColor& c); static const FLinearColor White, Black, Red, Green, Blue, Yellow, Transparent, Gray;
    FColor ToFColor(bool sRGB) const; static FLinearColor LerpUsingHSV(const FLinearColor& a, const FLinearColor& b, float t);
    FLinearColor operator*(float s) const { return {R * s, G * s, B * s, A * s}; } };
struct FBox { FVector Min, Max; FBox() {} FBox(const FVector& a, const FVector& b) : Min(a), Max(b) {} FVector GetCenter() const; FVector GetExtent() const; bool IsInside(const FVector& p) const; };
struct FBoxSphereBounds { FVector Origin, BoxExtent; double SphereRadius = 0; };

struct FMath {
    template <typename T> static T Clamp(T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }
    template <typename T> static T Max(T a, T b) { return a > b ? a : b; }
    template <typename T> static T Min(T a, T b) { return a < b ? a : b; }
    template <typename T> static T Abs(T a) { return a < 0 ? -a : a; }
    template <typename T> static T Square(T a) { return a * a; }
    template <typename T> static T Sign(T a) { return a > 0 ? 1 : (a < 0 ? -1 : 0); }
    template <typename T, typename U> static T Lerp(const T& a, const T& b, U t) { return a + (b - a) * t; }
    static FRotator Lerp(const FRotator& a, const FRotator& b, float t);
    static FRotator RLerp(const FRotator& a, const FRotator& b, float t, bool Shortest);
    template <typename T> static T Max3(T a, T b, T c) { return Max(Max(a, b), c); }
    static float FRand(); static float FRandRange(float a, float b); static double FRandRange(double a, double b); static int32 RandRange(int32 a, int32 b); static int32 RandHelper(int32 n); static int32 Rand(); static bool RandBool();
    static FVector VRand(); static FVector VRandCone(const FVector& Dir, float HalfAngleRad);
    static float Sqrt(float v); static double Sqrt(double v); static float InvSqrt(float v);
    static float Sin(float v); static float Cos(float v); static double Sin(double v); static double Cos(double v); static float Tan(float v); static float Atan2(float y, float x); static double Atan2(double y, double x); static float Acos(float v); static double Acos(double v);
    static void SinCos(float* s, float* c, float v); static void SinCos(double* s, double* c, double v);
    static float Pow(float a, float b); static double Pow(double a, double b); static float Exp(float a); static float Loge(float a); static float Fmod(float a, float b); static double Fmod(double a, double b);
    static int32 FloorToInt(float v); static int32 CeilToInt(float v); static int32 RoundToInt(float v); static int32 TruncToInt(float v); static float Frac(float v);
    static int32 FloorToInt(double v); static int32 CeilToInt(double v); static int32 RoundToInt(double v); static int32 TruncToInt(double v);
    static float RadiansToDegrees(float r); static float DegreesToRadians(float d); static double RadiansToDegrees(double r); static double DegreesToRadians(double d);
    static bool IsNearlyEqual(float a, float b, float tol = 1e-8f); static bool IsNearlyEqual(double a, double b, double tol = 1e-8); static bool IsNearlyZero(float a, float tol = 1e-8f); static bool IsNearlyZero(double a, double tol = 1e-8);
    template <typename T1, typename T2 = T1, typename T3 = T2, typename T4 = T3> static auto FInterpTo(T1 c, T2 t, T3 dt, T4 speed) { return c + (t - c) * dt * speed; }
    static float FInterpConstantTo(float c, float t, float dt, float speed);
    static FVector VInterpTo(const FVector& c, const FVector& t, float dt, float speed); static FVector VInterpConstantTo(const FVector& c, const FVector& t, float dt, float speed);
    static FRotator RInterpTo(const FRotator& c, const FRotator& t, float dt, float speed); static FRotator RInterpConstantTo(const FRotator& c, const FRotator& t, float dt, float speed);
    static float GetMappedRangeValueClamped(const FVector2D& in, const FVector2D& out, float v);
    static float GetMappedRangeValueUnclamped(const FVector2D& in, const FVector2D& out, float v);
    static float SmoothStep(float a, float b, float x); static float InterpEaseInOut(float a, float b, float t, float exp);
    static float UnwindDegrees(float a); static double UnwindDegrees(double a); static float FindDeltaAngleDegrees(float a, float b); static double FindDeltaAngleDegrees(double a, double b);
    static float PerlinNoise1D(float v); static float PerlinNoise2D(const FVector2D& v); static float PerlinNoise3D(const FVector& v);
    static bool LineSphereIntersection(const FVector& s, const FVector& d, double len, const FVector& o, double r);
    static FVector ClosestPointOnSegment(const FVector& p, const FVector& a, const FVector& b);
    static bool IsPowerOfTwo(uint32 v);
    static float WrapFloat(float a, float lo, float hi);
    template <typename T> static T Wrap(T v, T lo, T hi);
};
struct FRandomStream { FRandomStream() {} FRandomStream(int32 Seed); void Initialize(int32 Seed); float FRand() const; int32 RandRange(int32 a, int32 b) const; float FRandRange(float a, float b) const; int32 RandHelper(int32 n) const; FVector VRand() const; int32 GetCurrentSeed() const; };

// ---------- logging and screen messages ----------
enum class ELogVerbosity : uint8 { Fatal, Error, Warning, Display, Log, Verbose, VeryVerbose };
struct FLogCategoryBase { const char* Name = ""; };
#define DECLARE_LOG_CATEGORY_EXTERN(Name, Def, Comp) extern FLogCategoryBase Name;
#define DEFINE_LOG_CATEGORY(Name) FLogCategoryBase Name;
#define DEFINE_LOG_CATEGORY_STATIC(Name, Def, Comp) static FLogCategoryBase Name;
extern FLogCategoryBase LogTemp;
void UE_LogImpl(const FLogCategoryBase& Cat, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
#define UE_LOG(Cat, Verb, fmt, ...) UE_LogImpl(Cat, fmt, ##__VA_ARGS__)
#define UE_CLOG(Cond, Cat, Verb, fmt, ...) ((Cond) ? UE_LogImpl(Cat, fmt, ##__VA_ARGS__) : (void)0)
namespace EWorldType { enum Type { None, Game, Editor, PIE, EditorPreview, GamePreview, Inactive }; }
struct FURL { FURL(); explicit FURL(const TCHAR* S); FString Map; int32 Port = 7777; };
enum class EGetWorldErrorMode { ReturnNull, LogAndReturnNull, Assert };
class UEngine { public: UWorld* GetWorldFromContextObject(const UObject* O, EGetWorldErrorMode M) const; struct FWorldContext& CreateNewWorldContext(EWorldType::Type Type); void DestroyWorldContext(UWorld* W); void AddOnScreenDebugMessage(uint64 Key, float Time, FColor Color, const FString& Msg, bool bNewerOnTop = true, const FVector2D& Scale = FVector2D(1, 1));
    class UGameUserSettings* GetGameUserSettings(); };
extern UEngine* GEngine;
#define LINE_TERMINATOR "\n"

// ---------- objects, classes and reflection ----------
enum EObjectFlags { RF_NoFlags = 0, RF_Transient = 1, RF_Public = 2, RF_Standalone = 4 };
class FObjectInitializer;
class FArchive { public: bool IsLoading() const; bool IsSaving() const; template <typename T> FArchive& operator<<(T& v); };
struct FProperty { FName GetFName() const; };
struct FPropertyChangedEvent { FProperty* Property = nullptr; FProperty* MemberProperty = nullptr; FName GetPropertyName() const; FName GetMemberPropertyName() const; };
#define GET_MEMBER_NAME_CHECKED(Class, Member) FName(#Member)
class UObject {
public:
    UObject() {} virtual ~UObject() {}
    static UClass* StaticClass();
    UClass* GetClass() const; UObject* GetOuter() const; FName GetFName() const; FString GetName() const; FString GetPathName() const;
    virtual UWorld* GetWorld() const; bool IsA(UClass* C) const; template <typename T> bool IsA() const;
    bool IsValidLowLevel() const; bool IsPendingKill() const; void MarkAsGarbage(); bool IsTemplate() const;
    virtual void PostInitProperties(); virtual void PostLoad(); virtual void BeginDestroy(); virtual void Serialize(FArchive& Ar);
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& E);
#endif
    bool HasAnyFlags(EObjectFlags F) const; void AddToRoot(); void RemoveFromRoot(); bool Rename(const TCHAR* NewName = nullptr, UObject* NewOuter = nullptr);
    template <typename T> T* GetTypedOuter() const; bool Implements(UClass* C) const; template <typename T> bool Implements() const;
    void SaveConfig(); void LoadConfig();
    UFunction_Fwd* FindFunction(FName N) const;
    bool IsSupportedForNetworking() const;
    virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& Out) const;
    virtual bool IsNameStableForNetworking() const;
};
class UField : public UObject {};
class UStruct : public UField {};
class UScriptStruct : public UStruct {};
class UClass : public UStruct { public: UObject* GetDefaultObject() const; template <typename T> T* GetDefaultObject() const; bool IsChildOf(const UClass* C) const; template <typename T> bool IsChildOf() const; FString GetName() const; bool ImplementsInterface(const UClass* C) const; FText GetDisplayNameText() const; };
class UInterface : public UObject {};
class UEnum : public UField { public: FText GetDisplayNameTextByValue(int64 V) const; FString GetNameStringByValue(int64 V) const; };
template <typename E> UEnum* StaticEnum();
class UPackage : public UObject {};
UPackage* GetTransientPackage();

template <typename T> class TObjectPtr {
public:
    T* P = nullptr;
    TObjectPtr() {} TObjectPtr(T* p) : P(p) {} TObjectPtr(std::nullptr_t) {}
    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>> TObjectPtr(const TObjectPtr<U>& o) : P(o.P) {}
    T* operator->() const { return P; } T& operator*() const { return *P; } operator T*() const { return P; } T* Get() const { return P; }
    explicit operator bool() const { return P != nullptr; }
};
template <typename T> class TWeakObjectPtr { public: bool IsStale() const;
public:
    T* P = nullptr;
    TWeakObjectPtr() {} TWeakObjectPtr(T* p) : P(p) {} TWeakObjectPtr(const TObjectPtr<T>& p) : P(p.P) {}
    T* Get() const; bool IsValid() const; T* operator->() const { return P; } explicit operator bool() const { return P != nullptr; }
    bool operator==(const TWeakObjectPtr& o) const { return P == o.P; } bool operator<(const TWeakObjectPtr& o) const { return P < o.P; }
    void Reset() { P = nullptr; } TWeakObjectPtr& operator=(T* p) { P = p; return *this; }
};
template <typename T> uint32 GetTypeHash(const TWeakObjectPtr<T>& p) { return (uint32)(uintptr_t)p.P; }
template <typename T> class TStrongObjectPtr { public: T* P = nullptr; TStrongObjectPtr() {} explicit TStrongObjectPtr(T* p) : P(p) {} T* Get() const { return P; } T* operator->() const { return P; } explicit operator bool() const { return P != nullptr; } void Reset(T* p = nullptr) { P = p; } bool IsValid() const { return P != nullptr; } };
struct FSoftObjectPath { FSoftObjectPath() {} FSoftObjectPath(const FString& s); FString ToString() const; bool IsValid() const; UObject* TryLoad() const; UObject* ResolveObject() const; };
template <typename T> class TSoftObjectPtr { public: TSoftObjectPtr() {} TSoftObjectPtr(T* p); T* Get() const; T* LoadSynchronous() const; bool IsNull() const; bool IsValid() const; bool IsPending() const; FSoftObjectPath ToSoftObjectPath() const; FString ToString() const; };
template <typename T> class TSoftClassPtr { public: TSoftClassPtr() {} UClass* Get() const; UClass* LoadSynchronous() const; bool IsNull() const; FSoftObjectPath ToSoftObjectPath() const; };
template <typename T> class TSubclassOf {
public:
    UClass* C = nullptr;
    TSubclassOf() {} TSubclassOf(UClass* c) : C(c) {} TSubclassOf(std::nullptr_t) {}
    template <typename U, typename = std::enable_if_t<std::is_base_of_v<T, U>>> TSubclassOf(const TSubclassOf<U>& o) : C(o.C) {}
    UClass* operator->() const { return C; } operator UClass*() const { return C; } UClass* Get() const { return C; } T* GetDefaultObject() const;
};
template <typename T> class TScriptInterface { public: TScriptInterface() {} TScriptInterface(UObject* o); UObject* GetObject() const; T* GetInterface() const; T* operator->() const; explicit operator bool() const; };

template <typename T> T* Cast(UObject* o);
template <typename T> const T* Cast(const UObject* o);
template <typename T, typename U> T* Cast(const TObjectPtr<U>& o) { return Cast<T>((UObject*)o.P); }
template <typename T> T* CastChecked(UObject* o);
template <typename T, typename U> T* CastChecked(const TObjectPtr<U>& o) { return CastChecked<T>((UObject*)o.P); }
template <typename T> T* ExactCast(UObject* o);
bool IsValid(const UObject* o);
template <typename T> bool IsValid(const TObjectPtr<T>& o) { return IsValid((const UObject*)o.P); }
template <typename T> T* NewObject(UObject* Outer = (UObject*)GetTransientPackage(), UClass* C = nullptr, FName Name = NAME_None, EObjectFlags F = RF_NoFlags);
template <typename T> T* NewObject(UObject* Outer, FName Name, EObjectFlags F = RF_NoFlags);
template <typename T> T* NewObject(UObject* Outer, const char* Name, EObjectFlags F = RF_NoFlags);
template <typename T> T* GetMutableDefault(); template <typename T> const T* GetDefault();
template <typename T> T* LoadObject(UObject* Outer, const TCHAR* Path);
template <typename T> T* FindObject(UObject* Outer, const TCHAR* Name);
UObject* StaticLoadObject(UClass* C, UObject* Outer, const TCHAR* Path);
template <typename T> struct TObjectIterator { TObjectIterator(); explicit operator bool() const; TObjectIterator& operator++(); T* operator*() const; T* operator->() const; };
template <class T> struct ConstructorHelpers_Finder { ConstructorHelpers_Finder(const TCHAR* Path); bool Succeeded(); T* Object = nullptr; };
template <class T> struct ConstructorHelpers_ClassFinder { ConstructorHelpers_ClassFinder(const TCHAR* Path); bool Succeeded(); TSubclassOf<T> Class; };
struct ConstructorHelpers { template <class T> using FObjectFinder = ConstructorHelpers_Finder<T>; template <class T> using FClassFinder = ConstructorHelpers_ClassFinder<T>; };
struct FGCObject { virtual ~FGCObject() {} virtual void AddReferencedObjects(class FReferenceCollector& C) = 0; virtual FString GetReferencerName() const = 0; };
class FReferenceCollector { public: template <typename T> void AddReferencedObject(T*& O); template <typename T> void AddReferencedObject(TObjectPtr<T>& O); };
void CollectGarbage(EObjectFlags KeepFlags);

// ---------- delegates ----------
struct FDelegateHandle { bool IsValid() const; void Reset(); bool operator==(const FDelegateHandle& o) const; };
template <typename Sig> class TDelegate;
template <typename R, typename... A> class TDelegate<R(A...)> {
public:
    template <typename U> void BindUObject(U* o, R (U::*f)(A...));
    template <typename U> void BindUObject(U* o, R (U::*f)(A...) const);
    template <typename U> void BindUFunction(U* o, FName f);
    template <typename L> void BindLambda(L) {}
    template <typename L> void BindWeakLambda(UObject*, L) {}
    template <typename F> void BindStatic(F f);
    template <typename U> void BindSP(U* o, R (U::*f)(A...));
    template <typename U> static TDelegate CreateUObject(U* o, R (U::*f)(A...));
    template <typename U> static TDelegate CreateUObject(U* o, R (U::*f)(A...) const);
    template <typename U, typename F, typename P1, typename... P> static TDelegate CreateUObject(U* o, F f, P1&& p1, P&&... p) { return TDelegate(); }
    template <typename U, typename F, typename P1, typename... P> void BindUObject(U* o, F f, P1&& p1, P&&... p) {}
    template <typename L> static TDelegate CreateLambda(L) { return TDelegate(); }
    template <typename L> static TDelegate CreateWeakLambda(UObject*, L) { return TDelegate(); }
    template <typename U> static TDelegate CreateUFunction(U* o, FName f);
    bool IsBound() const; R Execute(A... a) const; bool ExecuteIfBound(A... a) const; void Unbind();
};
template <typename Sig> class TMulticastDelegate;
template <typename... A> class TMulticastDelegate<void(A...)> {
public:
    template <typename U> FDelegateHandle AddUObject(U* o, void (U::*f)(A...));
    template <typename U> FDelegateHandle AddUObject(U* o, void (U::*f)(A...) const);
    template <typename L> FDelegateHandle AddLambda(L) { return FDelegateHandle(); }
    template <typename L> FDelegateHandle AddWeakLambda(UObject*, L) { return FDelegateHandle(); }
    template <typename U> FDelegateHandle AddUFunction(U* o, FName f);
    FDelegateHandle Add(const TDelegate<void(A...)>& d);
    template <typename F> FDelegateHandle AddStatic(F f);
    bool Remove(FDelegateHandle h); void RemoveAll(const void* o); void Clear(); bool IsBound() const; void Broadcast(A... a) const;
};
template <typename Sig> class TDynDelegate;
template <typename R, typename... A> class TDynDelegate<R(A...)> {
public:
    template <typename U> void __Internal_BindDynamic(U* o, R (U::*f)(A...));
    void BindUFunction(UObject* o, FName f);
    bool IsBound() const; R Execute(A... a) const; bool ExecuteIfBound(A... a) const; void Unbind(); void Clear();
};
template <typename Sig> class TDynMulticast;
template <typename... A> class TDynMulticast<void(A...)> {
public:
    template <typename U> void __Internal_AddDynamic(U* o, void (U::*f)(A...));
    template <typename U> void __Internal_AddUniqueDynamic(U* o, void (U::*f)(A...));
    template <typename U> void __Internal_RemoveDynamic(U* o, void (U::*f)(A...));
    template <typename U> bool __Internal_IsAlreadyBound(U* o, void (U::*f)(A...)) const;
    void Add(const TDynDelegate<void(A...)>& d);
    void Broadcast(A... a) const; void Clear(); void RemoveAll(UObject* o); bool IsBound() const;
};
#define AddDynamic(o, f) __Internal_AddDynamic(o, f)
#define AddUniqueDynamic(o, f) __Internal_AddUniqueDynamic(o, f)
#define RemoveDynamic(o, f) __Internal_RemoveDynamic(o, f)
#define IsAlreadyBound(o, f) __Internal_IsAlreadyBound(o, f)
#define BindDynamic(o, f) __Internal_BindDynamic(o, f)

#define DECLARE_DELEGATE(N) using N = TDelegate<void()>;
#define DECLARE_DELEGATE_OneParam(N, T1) using N = TDelegate<void(T1)>;
#define DECLARE_DELEGATE_TwoParams(N, T1, T2) using N = TDelegate<void(T1, T2)>;
#define DECLARE_DELEGATE_ThreeParams(N, T1, T2, T3) using N = TDelegate<void(T1, T2, T3)>;
#define DECLARE_DELEGATE_RetVal(R, N) using N = TDelegate<R()>;
#define DECLARE_DELEGATE_RetVal_OneParam(R, N, T1) using N = TDelegate<R(T1)>;
#define DECLARE_MULTICAST_DELEGATE(N) using N = TMulticastDelegate<void()>;
#define DECLARE_MULTICAST_DELEGATE_OneParam(N, T1) using N = TMulticastDelegate<void(T1)>;
#define DECLARE_MULTICAST_DELEGATE_TwoParams(N, T1, T2) using N = TMulticastDelegate<void(T1, T2)>;
#define DECLARE_MULTICAST_DELEGATE_ThreeParams(N, T1, T2, T3) using N = TMulticastDelegate<void(T1, T2, T3)>;
#define DECLARE_EVENT(Owner, N) using N = TMulticastDelegate<void()>;
#define DECLARE_EVENT_OneParam(Owner, N, T1) using N = TMulticastDelegate<void(T1)>;
#define DECLARE_DYNAMIC_DELEGATE(N) struct N : TDynDelegate<void()> {};
#define DECLARE_DYNAMIC_DELEGATE_OneParam(N, T1, P1) struct N : TDynDelegate<void(T1)> {};
#define DECLARE_DYNAMIC_DELEGATE_TwoParams(N, T1, P1, T2, P2) struct N : TDynDelegate<void(T1, T2)> {};
#define DECLARE_DYNAMIC_DELEGATE_RetVal(R, N) struct N : TDynDelegate<R()> {};
#define DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(R, N, T1, P1) struct N : TDynDelegate<R(T1)> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE(N) struct N : TDynMulticast<void()> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(N, T1, P1) struct N : TDynMulticast<void(T1)> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(N, T1, P1, T2, P2) struct N : TDynMulticast<void(T1, T2)> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(N, T1, P1, T2, P2, T3, P3) struct N : TDynMulticast<void(T1, T2, T3)> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(N, T1, P1, T2, P2, T3, P3, T4, P4) struct N : TDynMulticast<void(T1, T2, T3, T4)> {};
#define DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(N, T1, P1, T2, P2, T3, P3, T4, P4, T5, P5) struct N : TDynMulticast<void(T1, T2, T3, T4, T5)> {};
#define DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(N, Owner, Var, T1, P1) struct N : TDynMulticast<void(T1)> {};

// ---------- timers ----------
struct FTimerHandle { bool IsValid() const; void Invalidate(); };
using FTimerDelegate = TDelegate<void()>;
class FTimerManager {
public:
    template <typename U> void SetTimer(FTimerHandle& H, U* o, void (U::*f)(), float Rate, bool bLoop = false, float FirstDelay = -1.f);
    void SetTimer(FTimerHandle& H, const FTimerDelegate& D, float Rate, bool bLoop, float FirstDelay = -1.f);
    void SetTimer(FTimerHandle& H, TFunction<void()> F, float Rate, bool bLoop, float FirstDelay = -1.f);
    FTimerHandle SetTimerForNextTick(const FTimerDelegate& D);
    template <typename L> FTimerHandle SetTimerForNextTick(L l);
    void ClearTimer(FTimerHandle& H); void ClearAllTimersForObject(const void* o); void PauseTimer(FTimerHandle H); void UnPauseTimer(FTimerHandle H);
    bool IsTimerActive(FTimerHandle H) const; bool TimerExists(FTimerHandle H) const; float GetTimerRemaining(FTimerHandle H) const; float GetTimerElapsed(FTimerHandle H) const; float GetTimerRate(FTimerHandle H) const;
};

// ---------- collision and hits ----------
enum ECollisionChannel { ECC_WorldStatic, ECC_WorldDynamic, ECC_Pawn, ECC_Visibility, ECC_Camera, ECC_PhysicsBody, ECC_Vehicle, ECC_Destructible,
    ECC_GameTraceChannel1, ECC_GameTraceChannel2, ECC_GameTraceChannel3, ECC_GameTraceChannel4, ECC_GameTraceChannel5, ECC_GameTraceChannel6, ECC_MAX };
enum ECollisionResponse { ECR_Ignore, ECR_Overlap, ECR_Block };
namespace ECollisionEnabled { enum Type { NoCollision, QueryOnly, PhysicsOnly, QueryAndPhysics }; }
enum EObjectTypeQuery { ObjectTypeQuery1, ObjectTypeQuery2, ObjectTypeQuery3, ObjectTypeQuery4, ObjectTypeQuery5, ObjectTypeQuery6 };
enum ETraceTypeQuery { TraceTypeQuery1, TraceTypeQuery2, TraceTypeQuery3, TraceTypeQuery4 };
namespace EDrawDebugTrace { enum Type { None, ForOneFrame, ForDuration, Persistent }; }
struct FHitResult {
    FVector Location, ImpactPoint, ImpactNormal, Normal, TraceStart, TraceEnd; float Distance = 0; float Time = 0; bool bBlockingHit = false; bool bStartPenetrating = false; FName BoneName; int32 Item = 0;
    TWeakObjectPtr<UPhysicalMaterial> PhysMaterial; TWeakObjectPtr<UPrimitiveComponent> Component;
    AActor* GetActor() const; UPrimitiveComponent* GetComponent() const; bool IsValidBlockingHit() const;
};
struct FOverlapResult { AActor* GetActor() const; UPrimitiveComponent* GetComponent() const; };
#define SCENE_QUERY_STAT(Name) FName(#Name)
struct FCollisionQueryParams { FCollisionQueryParams() {} FCollisionQueryParams(FName Tag, bool bTraceComplex = false, const AActor* Ignore = nullptr);
    void AddIgnoredActor(const AActor* A); void AddIgnoredActors(const TArray<AActor*>& A); void AddIgnoredComponent(const UPrimitiveComponent* C); bool bTraceComplex = false; bool bReturnPhysicalMaterial = false; static const FCollisionQueryParams DefaultQueryParam; };
struct FCollisionObjectQueryParams { FCollisionObjectQueryParams() {} FCollisionObjectQueryParams(ECollisionChannel C); void AddObjectTypesToQuery(ECollisionChannel C); static const FCollisionObjectQueryParams AllObjects; static const FCollisionObjectQueryParams AllDynamicObjects; };
struct FCollisionResponseParams { };
struct FCollisionShape { static FCollisionShape MakeSphere(float R); static FCollisionShape MakeBox(const FVector& E); static FCollisionShape MakeCapsule(float R, float HalfH); };
struct FQuat_Identity_Fwd;
void DrawDebugLine(const UWorld* W, const FVector& a, const FVector& b, const FColor& c, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0.f);
void DrawDebugSphere(const UWorld* W, const FVector& c, float r, int32 Seg, const FColor& col, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0.f);
void DrawDebugBox(const UWorld* W, const FVector& c, const FVector& e, const FColor& col, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0.f);
void DrawDebugPoint(const UWorld* W, const FVector& p, float Size, const FColor& c, bool bPersist = false, float Life = -1.f, uint8 Depth = 0);
void DrawDebugString(const UWorld* W, const FVector& p, const FString& t, AActor* Base = nullptr, const FColor& c = FColor::White, float Life = -1.f, bool bShadow = false, float Scale = 1.f);
void DrawDebugDirectionalArrow(const UWorld* W, const FVector& a, const FVector& b, float Size, const FColor& c, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0.f);
void DrawDebugCapsule(const UWorld* W, const FVector& c, float HalfH, float R, const FQuat& Rot, const FColor& col, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0);
void DrawDebugCone(const UWorld* W, const FVector& o, const FVector& d, float len, float a, float b, int32 seg, const FColor& c, bool bPersist = false, float Life = -1.f, uint8 Depth = 0, float Thick = 0);

// ---------- world, levels, ticking ----------
enum ELevelTick { LEVELTICK_TimeOnly, LEVELTICK_ViewportsOnly, LEVELTICK_All, LEVELTICK_PauseTick };
enum ETickingGroup { TG_PrePhysics, TG_StartPhysics, TG_DuringPhysics, TG_EndPhysics, TG_PostPhysics, TG_PostUpdateWork, TG_LastDemotable };
struct FTickFunction { bool bCanEverTick = false; bool bStartWithTickEnabled = true; float TickInterval = 0; ETickingGroup TickGroup = TG_PrePhysics; void SetTickFunctionEnable(bool b); };
struct FActorTickFunction : FTickFunction {};
struct FActorComponentTickFunction : FTickFunction {};
namespace EEndPlayReason { enum Type { Destroyed, LevelTransition, EndPlayInEditor, RemovedFromWorld, Quit }; }
enum class ESpawnActorCollisionHandlingMethod : uint8 { Undefined, AlwaysSpawn, AdjustIfPossibleButAlwaysSpawn, AdjustIfPossibleButDontSpawnIfColliding, DontSpawnIfColliding };
struct FActorSpawnParameters { AActor* Owner = nullptr; APawn* Instigator = nullptr; FName Name; ESpawnActorCollisionHandlingMethod SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::Undefined; bool bDeferConstruction = false; AActor* Template = nullptr; };
enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };
class FWorldDelegates_Fwd;
template <typename T> class TActorIterator { public: TActorIterator(const UWorld* W, UClass* C = nullptr); explicit operator bool() const; TActorIterator& operator++(); T* operator*() const; T* operator->() const; };
class UWorld : public UObject {
public:
    template <typename T> T* SpawnActor(UClass* C, const FVector& L, const FRotator& R, const FActorSpawnParameters& P = FActorSpawnParameters());
    template <typename T> T* SpawnActor(UClass* C, const FTransform& T_, const FActorSpawnParameters& P = FActorSpawnParameters());
    template <typename T> T* SpawnActor(const FVector& L, const FRotator& R, const FActorSpawnParameters& P = FActorSpawnParameters());
    template <typename T> T* SpawnActor(const FActorSpawnParameters& P = FActorSpawnParameters());
    static UWorld* CreateWorld(EWorldType::Type Type, bool bInformEngineOfWorld, FName Name = NAME_None, UPackage* Package = nullptr, bool bAddToRoot = true);
    bool InitializeActorsForPlay(const FURL& URL, bool bResetTime = true); void BeginPlay(); void DestroyWorld(bool bInformEngineOfWorld, UWorld* NewWorld = nullptr);
    template <typename T> T* SpawnActorDeferred(UClass* C, const FTransform& T_, AActor* Owner = nullptr, APawn* Instigator = nullptr, ESpawnActorCollisionHandlingMethod M = ESpawnActorCollisionHandlingMethod::Undefined);
    AActor* SpawnActor(UClass* C, const FVector* L = nullptr, const FRotator* R = nullptr, const FActorSpawnParameters& P = FActorSpawnParameters());
    bool LineTraceSingleByChannel(FHitResult& Out, const FVector& a, const FVector& b, ECollisionChannel C, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam, const FCollisionResponseParams& R = FCollisionResponseParams()) const;
    bool LineTraceMultiByChannel(TArray<FHitResult>& Out, const FVector& a, const FVector& b, ECollisionChannel C, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    bool LineTraceSingleByObjectType(FHitResult& Out, const FVector& a, const FVector& b, const FCollisionObjectQueryParams& O, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    bool SweepSingleByChannel(FHitResult& Out, const FVector& a, const FVector& b, const FQuat& R, ECollisionChannel C, const FCollisionShape& S, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    bool SweepMultiByChannel(TArray<FHitResult>& Out, const FVector& a, const FVector& b, const FQuat& R, ECollisionChannel C, const FCollisionShape& S, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    bool OverlapMultiByChannel(TArray<FOverlapResult>& Out, const FVector& p, const FQuat& R, ECollisionChannel C, const FCollisionShape& S, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    bool OverlapMultiByObjectType(TArray<FOverlapResult>& Out, const FVector& p, const FQuat& R, const FCollisionObjectQueryParams& O, const FCollisionShape& S, const FCollisionQueryParams& P = FCollisionQueryParams::DefaultQueryParam) const;
    FTimerManager& GetTimerManager() const;
    float GetTimeSeconds() const; float GetDeltaSeconds() const; float GetRealTimeSeconds() const; double GetUnpausedTimeSeconds() const;
    APlayerController* GetFirstPlayerController() const; template <typename T> T* GetFirstPlayerController() const;
    AGameModeBase* GetAuthGameMode() const; template <typename T> T* GetAuthGameMode() const;
    AGameStateBase* GetGameState() const; template <typename T> T* GetGameState() const;
    UGameInstance* GetGameInstance() const; template <typename T> T* GetGameInstance() const;
    template <typename T> T* GetSubsystem() const;
    ENetMode GetNetMode() const; bool IsServer() const; bool IsNetMode(ENetMode M) const; bool IsGameWorld() const; bool IsPaused() const;
    FString GetMapName() const;
    void ServerTravel(const FString& URL, bool bAbsolute = false, bool bShouldSkipGameNotify = false);
    class AWorldSettings* GetWorldSettings() const;
    ULevel* GetCurrentLevel() const;
    struct FPlayerIt { APlayerController* operator*() const; FPlayerIt& operator++(); explicit operator bool() const; APlayerController* Get() const; const FPlayerIt* operator->() const { return this; } };
    FPlayerIt GetPlayerControllerIterator() const;
};


// ---------- actors and components ----------
enum class EComponentMobility_Fwd;
namespace EComponentMobility { enum Type { Static, Stationary, Movable }; }
enum class EAttachmentRule : uint8 { KeepRelative, KeepWorld, SnapToTarget };
struct FAttachmentTransformRules { FAttachmentTransformRules(EAttachmentRule R, bool bWeld); FAttachmentTransformRules(EAttachmentRule L, EAttachmentRule Ro, EAttachmentRule S, bool bWeld);
    static const FAttachmentTransformRules KeepRelativeTransform, KeepWorldTransform, SnapToTargetNotIncludingScale, SnapToTargetIncludingScale; };
struct FDetachmentTransformRules { static const FDetachmentTransformRules KeepRelativeTransform, KeepWorldTransform; };
enum class ETeleportType : uint8 { None, TeleportPhysics, ResetPhysics };
struct FDamageEvent { FDamageEvent() {} FDamageEvent(TSubclassOf<UDamageType> T); TSubclassOf<UDamageType> DamageTypeClass; virtual ~FDamageEvent() {} bool IsOfType(int32 Id) const; static const int32 ClassID = 0; };
struct FPointDamageEvent : FDamageEvent { FPointDamageEvent() {} FPointDamageEvent(float D, const FHitResult& H, const FVector& Dir, TSubclassOf<UDamageType> T); FHitResult HitInfo; FVector ShotDirection; float Damage = 0; static const int32 ClassID = 1; };
struct FRadialDamageEvent : FDamageEvent { FVector Origin; static const int32 ClassID = 2; };
class UDamageType : public UObject { public: bool bCausedByWorld = false; float DamageImpulse = 0; };
enum class ENetRole_Fwd;
enum ENetRole { ROLE_None, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum class ENetDormancy : uint8 { DORM_Never, DORM_Awake, DORM_DormantAll, DORM_DormantPartial, DORM_Initial };

class UActorComponent : public UObject {
public:
    FActorComponentTickFunction PrimaryComponentTick;
    bool bAutoActivate = true; bool bWantsInitializeComponent = false;
    AActor* GetOwner() const; template <typename T> T* GetOwner() const; virtual UWorld* GetWorld() const override;
    virtual void BeginPlay(); virtual void EndPlay(const EEndPlayReason::Type R); virtual void InitializeComponent(); virtual void UninitializeComponent(); virtual void OnRegister(); virtual void OnUnregister();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction);
    ENetMode GetNetMode() const; void SetComponentTickEnabled(bool b); bool IsComponentTickEnabled() const; void SetComponentTickInterval(float s);
    virtual void Activate(bool bReset = false); virtual void Deactivate(); bool IsActive() const; void SetActive(bool b, bool bReset = false);
    void RegisterComponent(); void UnregisterComponent(); void DestroyComponent(bool bPromote = false);
    void SetIsReplicated(bool b); bool GetIsReplicated() const; bool IsNetSimulating() const; ENetRole GetOwnerRole() const; bool HasBegunPlay() const;
    TArray<FName> ComponentTags; bool ComponentHasTag(FName T) const;
    void SetIsReplicatedByDefault(bool b);
};
class USceneComponent : public UActorComponent {
public:
    EComponentMobility::Type Mobility = EComponentMobility::Movable;
    FVector GetComponentLocation() const; FRotator GetComponentRotation() const; FQuat GetComponentQuat() const; FVector GetComponentScale() const; FTransform GetComponentTransform() const; const FTransform& GetComponentToWorld() const;
    FVector GetRelativeLocation() const; FRotator GetRelativeRotation() const; FVector GetRelativeScale3D() const; FTransform GetRelativeTransform() const;
    void SetRelativeLocation(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetRelativeRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetRelativeLocationAndRotation(const FVector& v, const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetRelativeScale3D(const FVector& s); void SetRelativeTransform(const FTransform& t);
    void SetWorldLocation(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetWorldRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetWorldRotation(const FQuat& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetWorldLocationAndRotation(const FVector& v, const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetWorldScale3D(const FVector& s); void SetWorldTransform(const FTransform& t);
    void AddLocalRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddLocalOffset(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddWorldOffset(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddWorldRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddRelativeLocation(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddRelativeRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    FVector GetForwardVector() const; FVector GetRightVector() const; FVector GetUpVector() const;
    void SetupAttachment(USceneComponent* Parent, FName Socket = NAME_None);
    bool AttachToComponent(USceneComponent* Parent, const FAttachmentTransformRules& R, FName Socket = NAME_None);
    void DetachFromComponent(const FDetachmentTransformRules& R);
    USceneComponent* GetAttachParent() const; void GetChildrenComponents(bool bIncludeAll, TArray<USceneComponent*>& Out) const;
    FVector GetSocketLocation(FName S) const; FRotator GetSocketRotation(FName S) const; FTransform GetSocketTransform(FName S, int Space = 0) const; bool DoesSocketExist(FName S) const;
    void SetVisibility(bool b, bool bPropagate = false); void SetHiddenInGame(bool b, bool bPropagate = false); bool IsVisible() const;
    void SetMobility(EComponentMobility::Type M);
    FVector ComponentVelocity;
    FBoxSphereBounds Bounds;
};
struct FBodyInstance { void SetCollisionProfileName(FName N); FName GetCollisionProfileName() const; void SetInstanceSimulatePhysics(bool b); bool bSimulatePhysics = false; float GetBodyMass() const; };
struct FWalkableSlopeOverride {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FComponentHitSignature, UPrimitiveComponent*, HitComponent, AActor*, OtherActor, UPrimitiveComponent*, OtherComp, FVector, NormalImpulse, const FHitResult&, Hit);
struct FComponentBeginOverlapSignature : TDynMulticast<void(UPrimitiveComponent*, AActor*, UPrimitiveComponent*, int32, bool, const FHitResult&)> {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FComponentEndOverlapSignature, UPrimitiveComponent*, OverlappedComponent, AActor*, OtherActor, UPrimitiveComponent*, OtherComp, int32, OtherBodyIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FComponentCursorOverSignature, UPrimitiveComponent*, TouchedComponent, FKey_Fwd*, Dummy);
class UPrimitiveComponent : public USceneComponent {
public:
    void SetOnlyOwnerSee(bool b); void SetOwnerNoSee(bool b); bool bOnlyOwnerSee = false; bool bOwnerNoSee = false;
    FComponentHitSignature OnComponentHit; FComponentBeginOverlapSignature OnComponentBeginOverlap; FComponentEndOverlapSignature OnComponentEndOverlap;
    FBodyInstance BodyInstance;
    void SetCollisionEnabled(ECollisionEnabled::Type T); ECollisionEnabled::Type GetCollisionEnabled() const;
    void SetCollisionProfileName(FName N, bool bUpdateOverlaps = true); FName GetCollisionProfileName() const;
    void SetCollisionObjectType(ECollisionChannel C); void SetCollisionResponseToAllChannels(ECollisionResponse R); void SetCollisionResponseToChannel(ECollisionChannel C, ECollisionResponse R);
    void SetGenerateOverlapEvents(bool b); bool GetGenerateOverlapEvents() const; void SetNotifyRigidBodyCollision(bool b);
    void SetSimulatePhysics(bool b); bool IsSimulatingPhysics(FName Bone = NAME_None) const; void SetEnableGravity(bool b);
    void AddImpulse(const FVector& I, FName Bone = NAME_None, bool bVelChange = false); void AddImpulseAtLocation(const FVector& I, const FVector& L, FName Bone = NAME_None);
    void AddForce(const FVector& F, FName Bone = NAME_None, bool bAccelChange = false); void AddTorqueInDegrees(const FVector& T, FName Bone = NAME_None, bool bAccelChange = false);
    void AddRadialImpulse(const FVector& O, float R, float S, int Falloff, bool bVelChange = false); void AddRadialForce(const FVector& O, float R, float S, int Falloff, bool bAccelChange = false);
    void SetPhysicsLinearVelocity(const FVector& V, bool bAdd = false, FName Bone = NAME_None); FVector GetPhysicsLinearVelocity(FName Bone = NAME_None);
    void SetPhysicsAngularVelocityInDegrees(const FVector& V, bool bAdd = false, FName Bone = NAME_None);
    void SetMassOverrideInKg(FName Bone, float Mass, bool bOverride = true); float GetMass() const; void SetLinearDamping(float D); void SetAngularDamping(float D);
    void GetOverlappingActors(TArray<AActor*>& Out, TSubclassOf<AActor> Filter = nullptr) const; void GetOverlappingComponents(TArray<UPrimitiveComponent*>& Out) const; bool IsOverlappingActor(const AActor* A) const;
    void SetMaterial(int32 Index, UMaterialInterface* M); UMaterialInterface* GetMaterial(int32 Index) const; int32 GetNumMaterials() const;
    class UMaterialInstanceDynamic* CreateDynamicMaterialInstance(int32 Index, UMaterialInterface* Source = nullptr, FName Name = NAME_None);
    void SetCustomDepthStencilValue(int32 V); void SetRenderCustomDepth(bool b); void SetCastShadow(bool b);
    void SetScalarParameterValueOnMaterials(FName P, float V); void SetVectorParameterValueOnMaterials(FName P, const FVector& V);
    void IgnoreActorWhenMoving(AActor* A, bool b); virtual void WakeAllRigidBodies(); FVector GetCenterOfMass(FName Bone = NAME_None) const; void PutRigidBodyToSleep(FName Bone = NAME_None); void WakeRigidBody(FName Bone = NAME_None);
    bool CanCharacterStepUpOn = true; void SetCanEverAffectNavigation(bool b);
};
class UShapeComponent : public UPrimitiveComponent { public: void SetLineThickness(float t); FColor ShapeColor; void SetHiddenInGame(bool b, bool bPropagate = false); };
class UBoxComponent : public UShapeComponent { public: void SetBoxExtent(const FVector& E, bool bUpdate = true); FVector GetScaledBoxExtent() const; FVector GetUnscaledBoxExtent() const; };
class USphereComponent : public UShapeComponent { public: void SetSphereRadius(float R, bool bUpdate = true); float GetScaledSphereRadius() const; void InitSphereRadius(float R); };
class UCapsuleComponent : public UShapeComponent { public: void SetCapsuleSize(float R, float HalfH, bool bUpdate = true); void InitCapsuleSize(float R, float HalfH); float GetScaledCapsuleRadius() const; float GetScaledCapsuleHalfHeight() const; void SetCapsuleHalfHeight(float H, bool bUpdate = true); float GetUnscaledCapsuleHalfHeight() const; };
class UMeshComponent : public UPrimitiveComponent { public: void SetOverlayMaterial(UMaterialInterface* M); };
class UStaticMeshComponent : public UMeshComponent { public: bool SetStaticMesh(UStaticMesh* M); UStaticMesh* GetStaticMesh() const; };
class UInstancedStaticMeshComponent : public UStaticMeshComponent { public: int32 AddInstance(const FTransform& T, bool bWorldSpace = false); bool RemoveInstance(int32 I); void ClearInstances(); int32 GetInstanceCount() const; bool UpdateInstanceTransform(int32 I, const FTransform& T, bool bWorld = false, bool bMarkDirty = false, bool bTeleport = false); bool GetInstanceTransform(int32 I, FTransform& Out, bool bWorld = false) const; void SetCullDistances(int32 Start, int32 End); };
class UHierarchicalInstancedStaticMeshComponent : public UInstancedStaticMeshComponent {};
class UBillboardComponent : public UPrimitiveComponent {};
class UArrowComponent : public UPrimitiveComponent { public: void SetArrowColor(FLinearColor C); float ArrowSize = 1; };
class UTextRenderComponent : public UPrimitiveComponent { public: void SetText(const FText& T); void SetTextRenderColor(FColor C); void SetWorldSize(float S); };
class URotatingMovementComponent : public UActorComponent { public: FRotator RotationRate; };
class USplineComponent : public USceneComponent { public: float GetSplineLength() const; FVector GetLocationAtDistanceAlongSpline(float D, int Space) const; FRotator GetRotationAtDistanceAlongSpline(float D, int Space) const; FTransform GetTransformAtDistanceAlongSpline(float D, int Space, bool bScale = false) const; int32 GetNumberOfSplinePoints() const; FVector GetLocationAtSplinePoint(int32 I, int Space) const; float GetDistanceAlongSplineAtSplinePoint(int32 I) const; void SetClosedLoop(bool b, bool bUpdate = true); bool IsClosedLoop() const; float FindInputKeyClosestToWorldLocation(const FVector& L) const; float GetDistanceAlongSplineAtSplineInputKey(float K) const; };
namespace ESplineCoordinateSpace { enum Type { Local, World }; }
class ULightComponent : public USceneComponent { public: void SetIntensity(float I); void SetLightColor(FLinearColor C, bool bSRGB = true); float Intensity = 1; uint32 CastShadows : 1; };
class UDirectionalLightComponent : public ULightComponent { public: void SetAtmosphereSunLight(bool b); };
class USkyLightComponent : public ULightComponent { public: void RecaptureSky(); bool bRealTimeCapture = false; };
class UPointLightComponent : public ULightComponent { public: void SetAttenuationRadius(float R); };
class USpotLightComponent : public UPointLightComponent { public: void SetInnerConeAngle(float A); void SetOuterConeAngle(float A); };
class UAudioComponent : public USceneComponent { public: void Play(float StartTime = 0); void Stop(); void FadeIn(float D, float Vol = 1, float Start = 0); void FadeOut(float D, float Vol); bool IsPlaying() const; void SetSound(USoundBase* S); void SetVolumeMultiplier(float V); void SetPitchMultiplier(float P); void SetFloatParameter(FName N, float V); void SetBoolParameter(FName N, bool V); void SetIntParameter(FName N, int32 V); void SetTriggerParameter(FName N); };
class UWidgetComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActorBeginOverlapSignature, AActor*, OverlappedActor, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActorEndOverlapSignature, AActor*, OverlappedActor, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FActorHitSignature, AActor*, SelfActor, AActor*, OtherActor, FVector, NormalImpulse, const FHitResult&, Hit);
struct FTakePointDamageSignature : TDynMulticast<void(AActor*, float, AController*, FVector, UPrimitiveComponent*, FName, FVector, const UDamageType*, AActor*)> {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FTakeAnyDamageSignature, AActor*, DamagedActor, float, Damage, const UDamageType*, DamageType, AController*, InstigatedBy, AActor*, DamageCauser);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActorDestroyedSignature_Fwd, AActor*, A, AActor*, B);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FActorDestroyedSignature, AActor*, DestroyedActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActorEndPlaySignature, AActor*, Actor, EEndPlayReason::Type, EndPlayReason);

class AActor : public UObject {
public:
    AActor();
    FActorTickFunction PrimaryActorTick;
    TObjectPtr<USceneComponent> RootComponent;
    TArray<FName> Tags; bool bReplicates = false; bool bAlwaysRelevant = false; bool bNetLoadOnClient = true; float InitialLifeSpan = 0; float NetUpdateFrequency = 100; void SetNetUpdateFrequency(float F); float GetNetUpdateFrequency() const; void SetMinNetUpdateFrequency(float F); float MinNetUpdateFrequency = 2; float NetCullDistanceSquared = 0; bool bOnlyRelevantToOwner = false; ENetDormancy NetDormancy = ENetDormancy::DORM_Awake; bool bCanBeDamaged = true; bool bFindCameraComponentWhenViewTarget = true; bool bGenerateOverlapEventsDuringLevelStreaming = false;
    FActorBeginOverlapSignature OnActorBeginOverlap; FActorEndOverlapSignature OnActorEndOverlap; FActorHitSignature OnActorHit; FTakeAnyDamageSignature OnTakeAnyDamage; FTakePointDamageSignature OnTakePointDamage; FActorDestroyedSignature OnDestroyed; FActorEndPlaySignature OnEndPlay;
    virtual void BeginPlay(); virtual void EndPlay(const EEndPlayReason::Type R); virtual void Tick(float DeltaSeconds); virtual void PostInitializeComponents(); virtual void PreInitializeComponents(); virtual void OnConstruction(const FTransform& T); virtual void PostActorCreated(); virtual void Destroyed(); virtual void Reset(); virtual void PostNetInit();
    virtual void NotifyActorBeginOverlap(AActor* Other); virtual void NotifyActorEndOverlap(AActor* Other); virtual void NotifyHit(UPrimitiveComponent* My, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit);
    virtual float TakeDamage(float Damage, struct FDamageEvent const& Event, AController* Instigator, AActor* Causer);
    virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& Out) const override;
    virtual void OnRep_Owner(); virtual void OnRep_ReplicatedMovement(); virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const;
    virtual UWorld* GetWorld() const override; class UGameInstance* GetGameInstance() const; template <typename T> T* GetGameInstance() const;
    template <typename T> T* CreateDefaultSubobject(FName Name, bool bTransient = false);
    FVector GetActorLocation() const; FRotator GetActorRotation() const; FQuat GetActorQuat() const; FVector GetActorScale3D() const; FTransform GetActorTransform() const;
    FVector GetActorForwardVector() const; FVector GetActorRightVector() const; FVector GetActorUpVector() const; FVector GetVelocity() const;
    bool SetActorLocation(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    bool SetActorRotation(const FRotator& r, ETeleportType T = ETeleportType::None); bool SetActorRotation(const FQuat& r, ETeleportType T = ETeleportType::None);
    bool SetActorLocationAndRotation(const FVector& v, const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetActorScale3D(const FVector& s); bool SetActorTransform(const FTransform& t, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void SetActorRelativeLocation(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddActorLocalOffset(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddActorWorldOffset(const FVector& v, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddActorLocalRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    void AddActorWorldRotation(const FRotator& r, bool bSweep = false, FHitResult* Hit = nullptr, ETeleportType T = ETeleportType::None);
    float GetDistanceTo(const AActor* O) const; float GetHorizontalDistanceTo(const AActor* O) const; float GetSquaredDistanceTo(const AActor* O) const; float GetDotProductTo(const AActor* O) const;
    USceneComponent* GetRootComponent() const; bool SetRootComponent(USceneComponent* C);
    template <typename T> T* FindComponentByClass() const; UActorComponent* FindComponentByClass(TSubclassOf<UActorComponent> C) const;
    template <typename T> T* GetComponentByClass() const; UActorComponent* GetComponentByClass(TSubclassOf<UActorComponent> C) const;
    template <typename T> void GetComponents(TArray<T*>& Out, bool bIncludeChildActors = false) const;
    TArray<UActorComponent*> GetComponentsByTag(TSubclassOf<UActorComponent> C, FName Tag) const;
    void AddInstanceComponent(UActorComponent* C);
    virtual bool Destroy(bool bNetForce = false, bool bShouldModifyLevel = true); void SetLifeSpan(float S); float GetLifeSpan() const;
    bool WasRecentlyRendered(float Tolerance = 0.2f) const; FString GetActorLabel(bool bCreateIfNone = true) const; void SetActorHiddenInGame(bool b); bool IsHidden() const; void SetActorEnableCollision(bool b); bool GetActorEnableCollision() const; void SetActorTickEnabled(bool b); bool IsActorTickEnabled() const; void SetActorTickInterval(float S);
    bool ActorHasTag(FName T) const; AActor* GetOwner() const; template <typename T> T* GetOwner() const; virtual void SetOwner(AActor* O); APawn* GetInstigator() const; template <typename T> T* GetInstigator() const; AController* GetInstigatorController() const; void SetInstigator(APawn* P);
    bool HasAuthority() const; ENetRole GetLocalRole() const; ENetRole GetRemoteRole() const; ENetMode GetNetMode() const; bool IsNetMode(ENetMode M) const; void SetReplicates(bool b); void SetReplicateMovement(bool b); bool GetIsReplicated() const; void ForceNetUpdate(); void SetNetDormancy(ENetDormancy D); void FlushNetDormancy(); bool IsLocallyControlled_Fwd() const; class UNetConnection* GetNetConnection() const;
    void AttachToActor(AActor* Parent, const FAttachmentTransformRules& R, FName Socket = NAME_None); void AttachToComponent(USceneComponent* Parent, const FAttachmentTransformRules& R, FName Socket = NAME_None); void DetachFromActor(const FDetachmentTransformRules& R); AActor* GetAttachParentActor() const; void GetAttachedActors(TArray<AActor*>& Out, bool bReset = true, bool bRecursive = false) const;
    void GetOverlappingActors(TArray<AActor*>& Out, TSubclassOf<AActor> Filter = nullptr) const; bool IsOverlappingActor(const AActor* A) const;
    void EnableInput(APlayerController* PC); void DisableInput(APlayerController* PC); TObjectPtr<UInputComponent> InputComponent;
    void GetActorBounds(bool bOnlyColliding, FVector& Origin, FVector& Extent, bool bIncludeChildren = false) const; FBox GetComponentsBoundingBox(bool bNonColliding = false, bool bIncludeChildren = false) const;
    float GetWorldTimerManager_Dummy() const; FTimerManager& GetWorldTimerManager() const;
    virtual void GetActorEyesViewPoint(FVector& L, FRotator& R) const; virtual FVector GetTargetLocation(AActor* RequestedBy = nullptr) const;
    void SetCanBeDamaged(bool b); bool CanBeDamaged() const; virtual void FellOutOfWorld(const UDamageType& D); virtual void OutsideWorldBounds();
    bool IsPendingKillPending() const; bool HasActorBegunPlay() const; bool IsActorBeingDestroyed() const; void SetAutonomousProxy(bool b);
    void SetHidden_Dummy();
    virtual void PostEditChangeProperty(FPropertyChangedEvent& E) override;
    UActorComponent* AddComponentByClass(TSubclassOf<UActorComponent> C, bool bManualAttachment, const FTransform& T, bool bDeferredFinish);
    void FinishSpawning(const FTransform& T, bool bIsDefaultTransform = false);
    void DispatchBeginPlay();
    ULevel* GetLevel() const;
    FString GetActorNameOrLabel() const;
};
class AInfo : public AActor {};
class AStaticMeshActor : public AActor { public: UStaticMeshComponent* GetStaticMeshComponent() const; };
class ATriggerBox : public AActor {};
class ATriggerVolume : public AActor {};
class ATargetPoint : public AActor {};
class APlayerStart : public AActor { public: FName PlayerStartTag; };
class AWorldSettings : public AInfo { public: float TimeDilation = 1; float KillZ = -1048575.f; };
class ALevelScriptActor : public AActor {};
class UGameInstance : public UObject { public: virtual void Init(); virtual void Shutdown(); virtual void OnStart(); template <typename T> T* GetSubsystem() const; virtual UWorld* GetWorld() const override; APlayerController* GetFirstLocalPlayerController(const UWorld* W = nullptr) const; class ULocalPlayer* GetFirstGamePlayer() const; TArray<ULocalPlayer*> GetLocalPlayers() const; };
class ULocalPlayer : public UObject { public: template <typename T> T* GetSubsystem() const; template <typename T> static T* GetSubsystem(const ULocalPlayer* LP); APlayerController* GetPlayerController(const UWorld* W) const; APlayerController* PlayerController = nullptr; };
class UPlayer : public UObject {};
class UNetConnection : public UPlayer { public: FString LowLevelGetRemoteAddress(bool bAppendPort = false); };

#include "UE_Gameplay.h"
class ALight : public AActor { public: ULightComponent* GetLightComponent() const; };
class ADirectionalLight : public ALight { public: UDirectionalLightComponent* GetComponent() const; };
class ASkyLight : public AActor { public: USkyLightComponent* GetLightComponent() const; };

struct FWorldContext { void SetCurrentWorld(UWorld* W); UWorld* World() const; };
