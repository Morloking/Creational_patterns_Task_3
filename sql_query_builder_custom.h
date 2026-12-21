#pragma once
#include "sql_query_builder.h"

#include <map>
#include <utility>
#include <string>

namespace sql_query {
	class SqlSelectQueryBuilderCustom : public SqlSelectQueryBuilder {
	public:
		SqlSelectQueryBuilderCustom() = default;
		~SqlSelectQueryBuilderCustom() = default;
		SqlSelectQueryBuilderCustom& AddCustomWhere(
			const std::string& condition_column_name, 
			const char condition_symbol,
			const std::string& condition_value);
		void BuildWhereFragment(std::string& result) const override;
	private:
		std::map<std::string, std::pair<std::string, char>> custom_conditions_; // cond_name - (cond_value - cond_symbol);
	};
	
}