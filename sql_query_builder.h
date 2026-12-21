#pragma once

#include <map>
#include <string>
#include <vector>
#include <utility>

namespace sql_query {
	class SqlSelectQueryBuilder {
	public:
		SqlSelectQueryBuilder() = default;
		virtual ~SqlSelectQueryBuilder() = default;
		SqlSelectQueryBuilder& AddColumn(const std::string& column_name);
		SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;
		SqlSelectQueryBuilder& AddFrom(const std::string& table_name);
		SqlSelectQueryBuilder& AddWhere(const std::string& condition_column_name, const std::string& condition_value);
		SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& conditions_map) noexcept;
		std::string BuildQuery() const;
	protected:
		void BuildSelectFragment(std::string& result) const;
		void BuildFromFragment(std::string& result) const;
		virtual void BuildWhereFragment(std::string& result) const;
		std::vector<std::string> columns__;
		std::string table__ = {};
		std::vector<std::pair<std::string, std::string>> conditions_and_their_values__;
	};
	
}