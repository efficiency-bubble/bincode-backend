#pragma once
#include"../targets/dfg.hpp"
#include"entity_pool.hpp"
#include"value.hpp"
#include<cppp/span.hpp>
#include<unordered_map>
#include<vector>
namespace bbe::inter::dfg::impl{
    using namespace bbe::impl;
    class CompiledFunctionPool : public inter::impl::CompiledFunctionPool<targets::dfg::DataFlowGraph>{
        public:
            using inter::impl::CompiledFunctionPool<targets::dfg::DataFlowGraph>::CompiledFunctionPool;
            Value call(func_id,const std::vector<Value>&) const;
    };
}
namespace bbe::inter::dfg{
    BBE_EXPORT CompiledFunctionPool;
}
