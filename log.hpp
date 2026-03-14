#pragma once
#include <string>
#include <vector>


enum log_level_t {
	LOG_INFO = 0, LOG_WARNING, LOG_ERROR, LOG_CRITICAL
};

struct log_entry_t {
	std::string msg;
	log_level_t level;
	
	void print(void) const;
};

struct log_t {
	std::vector<log_entry_t> entries;
	bool auto_print = false;
	
	void add(log_level_t level, std::string msg);
	void print(log_level_t from = LOG_INFO) const;
	//TODO Save
};


extern log_t g_log;
