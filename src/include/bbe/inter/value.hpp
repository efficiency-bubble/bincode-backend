#pragma once
#include"../commons.hpp"
#include"../idfwd.hpp"
#include<cppp/type-variant.hpp>
#include<cppp/string.hpp> // value stringification
#include<cassert>
#include<vector>
namespace bbe::inter::impl{
    using namespace bbe::impl;
    class Value;
    struct uint32v{
        std::uint32_t value;
    };
    struct uint64v{
        std::uint64_t value;
    };
    struct sint32v{
        std::int32_t value;
    };
    struct sint64v{
        std::int64_t value;
    };
    struct boolv{
        bool value;
    };
    struct fptr{
        func_id id;
    };
    struct dptr{
        Value* pv;
    };
    struct pack;
    class Value{
        struct copy_construct{
            template<typename T>
            void* operator()(const T& v) const{
                return new T(v);
            }
        };
        using val_t = cppp::type_heap_variant<uint32v,uint64v,sint32v,sint64v,boolv,pack,fptr,dptr>;
        val_t _value;
        public:
            Value() = default;
            template<typename T> requires(!std::is_same_v<std::remove_cvref_t<T>,Value>)
            Value(T&& v) : _value(std::forward<T>(v)){}
            Value(Value&&) noexcept = default;
            Value(const Value& other) : _value(other._value.index(),other._value?other._value.dispatch(copy_construct()):nullptr){}
            Value& operator=(Value&&) noexcept = default;
            Value& operator=(const Value& other){
                _value.reset(other._value.index(),other._value?other._value.dispatch(copy_construct()):nullptr);
                return *this;
            }
            template<typename T>
            bool holds() const{
                return _value && _value.tell() == val_t::index_of<T>;
            }
            template<typename T>
            T& get() &{
                assert(holds<T>());
                return _value.get<T>();
            }
            template<typename T>
            const T& get() const &{
                assert(holds<T>());
                return _value.get<T>();
            }
            template<typename T>
            T&& get() &&{
                assert(holds<T>());
                return std::move(_value.get<T>());
            }
            template<typename T>
            const T&& get() const &&{
                assert(holds<T>());
                return std::move(_value.get<T>());
            }
            template<typename T>
            constexpr static std::size_t index_of = val_t::index_of<T>;
            std::size_t tell() const{
                return _value.tell();
            }
            val_t& value(){
                return _value;
            }
            const val_t& value() const{
                return _value;
            }
            bool empty() const{
                return _value.empty();
            }
            ~Value() = default;
    };
    struct pack{
        std::vector<Value> values;
    };
    void stringify(const Value&,cppp::str&);
}
namespace bbe::inter{
    BBE_EXPORT uint32v;
    BBE_EXPORT uint64v;
    BBE_EXPORT sint32v;
    BBE_EXPORT sint64v;
    BBE_EXPORT boolv;
    BBE_EXPORT pack;
    BBE_EXPORT fptr;
    BBE_EXPORT dptr;
    BBE_EXPORT Value;
    BBE_EXPORT stringify;
}
