#include "log.hpp"
#include <iostream>


log_t g_log;


void log_entry_t::print(void) const {
	std::string deco;
	switch (level) {
		case LOG_INFO:
			deco = "[I]";
			break;
		case LOG_WARNING:
			deco = "[\e[93mW\e[0m]";
			break;
		case LOG_ERROR:
			deco = "[\e[91mE\e[0m]";
			break;
		case LOG_CRITICAL:
			deco = "[\e[31mC\e[0m]";
			break;
	}
	
	std::cout << deco << ' ' << msg << std::endl;
}


void log_t::add(log_level_t level, std::string msg) {
	log_entry_t e{msg, level};
	if (auto_print) e.print();
	entries.push_back(std::move(e));
}

void log_t::print(log_level_t from) const {
	for (const log_entry_t& e : entries) {
		if (e.level < from) continue;
		e.print();
	}
}
