/* Copyright (c) 2021 OceanBase and/or its affiliates. All rights reserved.
miniob is licensed under Mulan PSL v2.
You can use this software according to the terms and conditions of the Mulan PSL v2.
You may obtain a copy of Mulan PSL v2 at:
         http://license.coscl.org.cn/MulanPSL2
THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
See the Mulan PSL v2 for more details. */

#include "common/type/date_type.h"
#include "common/value.h"
#include "common/lang/comparator.h"
#include "common/lang/sstream.h"
#include "common/log/log.h"
#include "common/lang/string.h"
#include <sstream>
#include <iomanip>

int DateType::compare(const Value &left, const Value &right) const
{
  ASSERT(left.attr_type() == AttrType::DATES, "left type is not date");
  // For simplicity, we only compare DATE with DATE.
  // Type casting should be handled at a higher level.
  ASSERT(right.attr_type() == AttrType::DATES, "right type is not date");
  int32_t left_val  = left.get_date();
  int32_t right_val = right.get_date();
  return common::compare_int((void *)&left_val, (void *)&right_val);
}

RC DateType::add(const Value &left, const Value &right, Value &result) const
{
  // Date arithmetic is complex, not implemented for now.
  return RC::UNIMPLEMENTED;
}
RC DateType::subtract(const Value &left, const Value &right, Value &result) const
{
  // Date arithmetic is complex, not implemented for now.
  return RC::UNIMPLEMENTED;
}
RC DateType::multiply(const Value &left, const Value &right, Value &result) const
{
  return RC::UNIMPLEMENTED;
}

RC DateType::divide(const Value &left, const Value &right, Value &result) const
{
  return RC::UNIMPLEMENTED;
}

RC DateType::negative(const Value &val, Value &result) const
{
  return RC::UNIMPLEMENTED;
}

bool is_valid_date(int year, int month, int day) {
    if (year < 1900 || year > 9999 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    static const int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int max_day = days_in_month[month - 1];
    // Check for leap year in February
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        max_day = 29;
    }
    return day <= max_day;
}

// Parses a string in "YYYY-MM-DD" format and sets the value.
RC DateType::set_value_from_str(Value &val, const string &data) const
{
  int year, month, day;
  sscanf(data.c_str(), "%d-%d-%d", &year, &month, &day);

  LOG_WARN("cnm:%d, %d, %d", year, month, day);
    
  // Basic validation
  if (!is_valid_date(year, month, day)) {
      LOG_WARN("cnm,bu he fa");
      return RC::SCHEMA_FIELD_TYPE_MISMATCH;
  }

  int32_t date_val = year * 10000 + month * 100 + day;
  val.set_date(date_val);
  return RC::SUCCESS;
}

// Formats the integer value to a "YYYY-MM-DD" string.
RC DateType::to_string(const Value &val, string &result) const
{
  int32_t date_val = val.value_.int_value_;
  
  int year = date_val / 10000;
  int month = (date_val / 100) % 100;
  int day = date_val % 100;

  std::ostringstream oss;
  oss << year << '-' << std::setfill('0') << std::setw(2) << month << '-'
      << std::setw(2) << day;
  result = oss.str();

  LOG_WARN("mmp:%s", result);


  return RC::SUCCESS;
}

RC DateType::cast_to(const Value &val, AttrType type, Value &result) const
{
  ASSERT(val.attr_type() == AttrType::DATES, "value type is not date");
  switch (type) {
    case AttrType::INTS: {
      result.set_int(val.get_int());
      break;
    }
    case AttrType::FLOATS: {
      result.set_float(val.get_float());
      break;
    }
    case AttrType::CHARS: {
      string str;
      to_string(val, str);
      result.set_string(str.c_str());
      break;
    }
    case AttrType::BOOLEANS: {
      result.set_boolean(val.get_boolean());
      break;
    }
    case AttrType::DATES: {
      result.set_date(val.get_date());
      break;
    }
    default:
      return RC::SCHEMA_FIELD_TYPE_MISMATCH;
  }
  return RC::SUCCESS;
}