#include "sql_query_builder.h"

#include <cstddef>
#include <string>
#include <stdexcept>
#include <vector>
#include <utility>
namespace sql_query {
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumn(const std::string& column_name) {
        if (column_name.empty()) { return *this; }
        columns__.push_back(column_name);
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumns(const std::vector<std::string>& columns) noexcept {
        if (columns.empty()) { return *this; }
        for (const auto& column : columns) {
            if (!column.empty()) {
                columns__.push_back(column);
            }
        }
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddFrom(const std::string& table_name) {
        if (table_name.empty()) { return *this; }
        table__ = table_name;
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::string& condition_column_name, const std::string& condition_value) {
        if (condition_column_name.empty() || condition_value.empty()) { return *this; }
        std::pair<std::string, std::string> pair_cond_col_name_and_cond_val{ condition_column_name, condition_value };
        conditions_and_their_values__.push_back(pair_cond_col_name_and_cond_val);
        return *this;
    }
    SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& conditions_map) noexcept {
        if (conditions_map.empty()) { return *this; }
        for (const auto& cond_name_val : conditions_map) {
            if (cond_name_val.first.empty() || cond_name_val.second.empty()) { continue; }
            std::pair<std::string, std::string> pair_cond_col_name_and_cond_val{ cond_name_val.first, cond_name_val.second };
            conditions_and_their_values__.push_back(pair_cond_col_name_and_cond_val);
        }
        return *this;
    }
    std::string SqlSelectQueryBuilder::BuildQuery() const {
        std::string result;
        BuildSelectFragment(result);
        BuildFromFragment(result);
        BuildWhereFragment(result); 
        return result;
    }

    void SqlSelectQueryBuilder::BuildSelectFragment(std::string& result) const {
        if (!columns__.empty()) {
            result.append("SELECT ");
        }
        else {
            result.append("SELECT * ");
        }

        std::string columns_str;

        for (std::size_t i = 0; i < columns__.size(); ++i) {
            if (i > 0) { columns_str.append(", "); }
            columns_str.append(columns__[i]);
        }

        result.append(columns_str);
    }

    void SqlSelectQueryBuilder::BuildFromFragment(std::string& result) const {
        if (!table__.empty()) {
            result.append(" FROM ");
        }
        else { throw std::runtime_error("Empty table - invalid request"); }

        result.append(table__);
    }

    void SqlSelectQueryBuilder::BuildWhereFragment(std::string& result) const {
        if (!conditions_and_their_values__.empty()) {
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
        result.append(";");
    }

}