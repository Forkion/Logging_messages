#include "../../lib/headers/message.hpp"
#include "../headers/main_tests.hpp"

TEST(my_class_message, constructors_operators) {
  message mes1("test text1", medium);
  EXPECT_EQ(mes1.getText(), "test text1");
  EXPECT_EQ(mes1.getImp(), medium);
  EXPECT_FALSE(mes1.getTimeString().empty());

  message mes3(mes1);
  EXPECT_EQ(mes1, mes3);

  message mes4 = message("test text2", medium);
  EXPECT_FALSE(mes1 == mes4);

  using namespace chrono;
  auto new_time = system_clock::now();
  time_t new_time_t =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  tm local_time = {};
  localtime_r(&new_time_t, &local_time);
  stringstream ss;
  ss << put_time(&local_time, "%Y-%m-%d %H-%M-%S");
  string time_str = ss.str();

  message mes5("test text3", high, time_str);
  EXPECT_EQ(mes5.getText(), "test text3");
  EXPECT_EQ(mes5.getImp(), high);
  EXPECT_EQ(mes5.getTimeString(), time_str);
}

TEST(my_class_message, setValue) {
  message mes("test text1", low);
  mes.setValue("test text2", high);
  EXPECT_EQ(mes.getText(), "test text2");
  EXPECT_EQ(mes.getImp(), high);
}

TEST(my_class_message, setText) {
  message mes("test text1", low);
  mes.setText("test text2");
  EXPECT_EQ(mes.getText(), "test text2");
}

TEST(my_class_message, setImp) {
  message mes("test text1", low);
  mes.setImp(high);
  EXPECT_EQ(mes.getImp(), high);
}

TEST(my_class_message, setTime_getTimeString) {
  message mes("test text1", low);
  using namespace chrono;
  auto new_time = system_clock::now();
  time_t new_time_t =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  tm local_time = {};
  localtime_r(&new_time_t, &local_time);
  stringstream ss;
  ss << put_time(&local_time, "%Y-%m-%d %H-%M-%S");
  string time_str = ss.str();

  mes.setTime(time_str);

  EXPECT_EQ(mes.getTimeString(), time_str);
}

TEST(my_class_message, setTime_getTimeTM) {
  message mes("test text1", low);
  using namespace chrono;
  auto new_time = system_clock::now();
  time_t new_time_t =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  tm local_time = {};
  localtime_r(&new_time_t, &local_time);
  stringstream ss;
  ss << put_time(&local_time, "%Y-%m-%d %H-%M-%S");
  string time_str = ss.str();

  mes.setTime(time_str);

  tm actual_tm = mes.getTimeTM();
  EXPECT_EQ(actual_tm.tm_year, local_time.tm_year);
  EXPECT_EQ(actual_tm.tm_mon, local_time.tm_mon);
  EXPECT_EQ(actual_tm.tm_mday, local_time.tm_mday);
  EXPECT_EQ(actual_tm.tm_hour, local_time.tm_hour);
  EXPECT_EQ(actual_tm.tm_min, local_time.tm_min);
  EXPECT_EQ(actual_tm.tm_sec, local_time.tm_sec);
}

TEST(my_class_message, setTime_getTimeChrono) {
  message mes("test text1", low);
  using namespace chrono;
  auto new_time = system_clock::now();
  time_t new_time_t =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  tm local_time = {};
  localtime_r(&new_time_t, &local_time);
  stringstream ss;
  ss << put_time(&local_time, "%Y-%m-%d %H-%M-%S");
  string time_str = ss.str();

  mes.setTime(time_str);

  auto actual_chrono = mes.getTimeChrono();
  // auto a = mes.getTimeString();

  // cout << time_str << endl;
  // cout << a << endl;

  auto actual_seconds =
      duration_cast<seconds>(actual_chrono.time_since_epoch()).count();
  auto expected_seconds =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  EXPECT_EQ(actual_seconds, expected_seconds);
}

TEST(my_class_message, check_throw) {
  message mes("test text1", low);
  EXPECT_THROW(message("", low), invalid_argument);
  EXPECT_THROW(mes.setText(""), invalid_argument);
  EXPECT_THROW(mes.setTime(""), invalid_argument);
  EXPECT_THROW(mes.setTime("qwe"), invalid_argument);
  tm* local_time = nullptr;
  EXPECT_THROW(mes.setTime(local_time), invalid_argument);
}
