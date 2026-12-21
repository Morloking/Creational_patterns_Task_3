#include <iostream>
#include <stdexcept>

#include "sql_query_builder_custom.h"

int main() {
	try { 
		sql_query::SqlSelectQueryBuilderCustom query_builder_custom;
		query_builder_custom.AddColumns({ "name","phone" }).AddFrom("students");
		query_builder_custom.AddWhere("id", "42");
		query_builder_custom.AddCustomWhere("age", '>', "18");
		std::cout << query_builder_custom.BuildQuery() << "\n";
	}
	catch (const std::exception& ex) {
		std::cout << "Error: " << ex.what() << "\n";
		return 1;
	}
	catch (...) {
		std::cout << "Unknown error " << "\n";
		return 2;
	}
	return 0;
}