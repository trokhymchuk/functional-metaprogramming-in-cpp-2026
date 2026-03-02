#include <iostream>

template<std::size_t StaticBufferCapacity = 3>
class SSOEnabledString {
    std::size_t size_{ 0 };
    bool is_sso_{ true };
    union {
        char* dynamic_buffer_;
        char  static_buffer_[StaticBufferCapacity + 1];
    };
public:
    SSOEnabledString() noexcept : size_(0), static_buffer_(true) {
        static_buffer_[0] = '\0';
    }

    template<std::size_t N>
    SSOEnabledString(const char(&lit)[N],
        int* [(N - 1) <= StaticBufferCapacity] = nullptr) noexcept :
        size_(N - 1), is_sso_(true) {
        std::memcpy(static_buffer_, lit, N);
    }

    template<std::size_t N, int = 0>
    SSOEnabledString(const char(&lit)[N],
        int* [(N - 1) > StaticBufferCapacity] = nullptr) :
        size_(N - 1), is_sso_(false) {
        dynamic_buffer_ = new char[size_ + 1];
        std::memcpy(dynamic_buffer_, lit, N);
    }

    ~SSOEnabledString() { if (!is_sso()) delete[] dynamic_buffer_; }
    const char* c_str() const noexcept {
        return is_sso_ ? static_buffer_ : dynamic_buffer_;
    }
    std::size_t size()  const noexcept { return size_; }
    bool is_sso() const noexcept { return is_sso_; }
};

int main() {
    SSOEnabledString s1{ "123" };
    SSOEnabledString s2{ "1234" };

    std::cout << "s1: is sso? : " << s1.is_sso() << '\n';
    std::cout << "s2: is sso? : " << s2.is_sso() << '\n';

}
