#include "sql_query_builder_custom.h"

#include <iterator>
#include <map>
#include <utility>
#include <string>
#include <stdexcept>

namespace sql_query {
	SqlSelectQueryBuilderCustom& SqlSelectQueryBuilderCustom::AddCustomWhere(
		const std::string& condition_column_name, 
		const char condition_symbol, 
		const std::string& condition_value) {
        if (condition_column_name.empty() || condition_value.empty()) { return *this; }
        if (condition_symbol != '>' && condition_symbol != '<') { return *this; }
        std::pair<std::string, char> val_and_cond_symb{ condition_value , condition_symbol };
        custom_conditions_[condition_column_name] = val_and_cond_symb;
        return *this;
	}
	void SqlSelectQueryBuilderCustom::BuildWhereFragment(std::string& result) const {
        if (!conditions_and_their_values__.empty() || !custom_conditions_.empty()) {
            result.append(" WHERE ");
        }

        std::string conditions_str;
        for (std::size_t i = 0; i < conditions_and_their_values__.size(); ++i) {
            if (i > 0) { conditions_str.append(" AND "); }
            conditions_str.append(conditions_and_their_values__[i].first);
            conditions_str.append("=");
            conditions_str.append(conditions_and_their_values__[i].second);
        }
        result.append(conditions_str);

        std::string custom_conditions_str;
        for (std::size_t i = 0; i < custom_conditions_.size(); ++i) {
            if (i > 0 || !conditions_str.empty()) { custom_conditions_str.append(" AND "); }
            auto it = custom_conditions_.begin();
            std::advance(it, i);
            custom_conditions_str.append(it->first);
            custom_conditions_str.push_back(it->second.second);
            custom_conditions_str.append(it->second.first);
        }
        result.append(custom_conditions_str);
        result.append(";");
	}
}