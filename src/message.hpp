#pragma once

#include <vector>

#include "question.hpp"
#include "record.hpp"

namespace libdnsxx
{

    class message
    {
    private:
        std::vector<question> _question_list;
        std::vector<record>   _answer_list;
        std::vector<record>   _authority_list;
        std::vector<record>   _additional_list;
    };

}; // namespace libdnsxx
