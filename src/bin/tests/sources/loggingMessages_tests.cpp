#include "../../lib/headers/loggingMessages.hpp"
#include "../headers/main_tests.hpp"

TEST(my_class_loggingMessages, constructors) {
  loggingMessages log1("name", high);
  EXPECT_EQ(log1.get_name(), "name");
  EXPECT_EQ(log1.get_default_imp(), high);
}

TEST(my_class_loggingMessages, set_name) {
  loggingMessages log1("name", high);
  log1.set_name("eman");
  EXPECT_EQ(log1.get_name(), "eman");
}

TEST(my_class_loggingMessages, set_default_imp) {
  loggingMessages log1("name", high);
  log1.set_default_imp(medium);
  EXPECT_EQ(log1.get_default_imp(), medium);
}

TEST(my_class_loggingMessages, push_back_string) {
  loggingMessages log1("name", low);
  message mes1("first string", low);
  log1.push_back("first string", low);
  EXPECT_EQ(log1.size(), 1);
  EXPECT_EQ(log1[0], mes1);
}

TEST(my_class_loggingMessages, push_back_copy_message) {
  loggingMessages log1("name", medium);
  message mes1("first string", medium);
  log1.push_back(mes1);
  EXPECT_EQ(log1.size(), 1);
  EXPECT_EQ(log1[0], mes1);
}

TEST(my_class_loggingMessages, push_back_assigment_message) {
  loggingMessages log1("name", high);
  message mes1("test text1", high);
  log1.push_back(move(mes1));
  EXPECT_EQ(log1.size(), 1);
  EXPECT_EQ(log1[0].getText(), mes1.getText());
}

TEST(my_class_loggingMessages, push_erase_message) {
  loggingMessages log1("name", high);
  log1.push_back("test text1");
  log1.erase(0);
  EXPECT_FALSE(log1.size());
}

TEST(my_class_loggingMessages, operator1) {
  loggingMessages log1("name", high);
  message mes1("test text1", high);
  log1.push_back(move(mes1));
  EXPECT_EQ(mes1, log1[0]);
}

TEST(my_class_loggingMessages, operator2) {
  loggingMessages log1("name", high);
  const message mes1("test text1", high);
  log1.push_back(mes1);
  const message& mes2(log1[0]);
  EXPECT_EQ(mes2, log1[0]);
}

TEST(my_class_loggingMessages, const_operator) {
  loggingMessages log1("name", high);
  message mes1("test text1", high);
  log1.push_back(move(mes1));
  const loggingMessages log2(log1);
  EXPECT_EQ(log1[0], log2[0]);
}

TEST(my_class_loggingMessages, check_throw) {
  loggingMessages log1("name", high);
  message mes1("test text1", high);
  log1.push_back(move(mes1));

  EXPECT_THROW(loggingMessages("", high), invalid_argument);
  EXPECT_THROW(log1.erase(2), out_of_range);
  EXPECT_THROW(log1[2], out_of_range);
}

bool fileExists(const std::string& filename) {
  std::ifstream file(filename);
  return file.is_open();
}

std::string readFile(const std::string& filename) {
  std::ifstream file(filename);
  std::string content;
  std::string line;
  while (std::getline(file, line)) {
    content += line + "\n";
  }
  return content;
}

TEST(loggingMessagesTest, saveAndLoad_roundtrip) {
  loggingMessages log1("test_roundtrip", low);
  log1.push_back("Message 1", medium);
  log1.push_back("Message 2", high);
  log1.saveToFile();

  loggingMessages log2("test_roundtrip", low);
  log2.loadFromFile();

  EXPECT_EQ(log2.size(), 2);
  EXPECT_EQ(log2.get_default_imp(), low);
  EXPECT_EQ(log2[0].getText(), "Message 1");
  EXPECT_EQ(log2[0].getImp(), medium);
  EXPECT_EQ(log2[1].getText(), "Message 2");
  EXPECT_EQ(log2[1].getImp(), high);
}

TEST(loggingMessagesTest, saveToFile_empty) {
  loggingMessages log1("test_empty", low);
  log1.saveToFile();

  EXPECT_TRUE(fileExists("test_empty.txt"));

  std::remove("test_empty.txt");
}

TEST(loggingMessagesTest, loadFromFile_not_exists) {
  loggingMessages log1("non_existent", low);
  EXPECT_THROW(log1.loadFromFile(), std::runtime_error);
}

TEST(loggingMessagesTest, saveToFile_filters) {
  loggingMessages log1("test_filters", high);
  log1.push_back("Low message", low);
  log1.push_back("High message", high);
  log1.saveToFile();

  std::string content = readFile("test_filters.txt");
  EXPECT_EQ(content.find("Low message"), std::string::npos);
  EXPECT_NE(content.find("High message"), std::string::npos);

  std::remove("test_filters.txt");
}

TEST(loggingMessagesTest, saveToFile_invalid_name) {
  loggingMessages log1("a////", low);
  EXPECT_THROW(log1.saveToFile(), std::runtime_error);
}

TEST(loggingMessagesTest, loadFromFile_empty) {
  loggingMessages log1("test_empty_load", low);
  log1.saveToFile();

  log1.loadFromFile();
  EXPECT_EQ(log1.size(), 0);

  std::remove("test_empty_load.txt");
}
