#include <Arduino.h>
#include <unity.h>

#include <state.h>

using namespace FSM;

namespace {
  int tooHotCount = 0;
  bool tooHotLastComp = false;
  Number tooHotLastValue = Number(0);

  int chainCallbackCount = 0;
  bool chainLastComp = false;
  Number chainLastInput = Number(0);

  int multiChainSourceCount = 0;
  Number multiChainSourceLastInput = Number(0);
  int multiChainLevel2Count = 0;
  int multiChainLevel3Count = 0;
  int multiChainTerminalCount = 0;

  void resetCounters() {
    tooHotCount = 0;
    tooHotLastComp = false;
    tooHotLastValue = Number(0);

    chainCallbackCount = 0;
    chainLastComp = false;
    chainLastInput = Number(0);

    multiChainSourceCount = 0;
    multiChainSourceLastInput = Number(0);
    multiChainLevel2Count = 0;
    multiChainLevel3Count = 0;
    multiChainTerminalCount = 0;
  }

  void onTooHot(bool comp, const Number& value) {
    tooHotCount++;
    tooHotLastComp = comp;
    tooHotLastValue = value;
  }

  Number computeChainValue(bool comp, const Number& value) {
    chainCallbackCount++;
    chainLastComp = comp;
    chainLastInput = value;
    return value + Number(1);
  }

  bool sourceNumberToBool(bool comp, const Number& value) {
    (void)comp;
    multiChainSourceCount++;
    multiChainSourceLastInput = value;
    return value > Number(10);
  }

  bool chainBoolLevel2(bool comp, const bool& value) {
    (void)comp;
    multiChainLevel2Count++;
    return value;
  }

  bool chainBoolLevel3(bool comp, const bool& value) {
    (void)comp;
    multiChainLevel3Count++;
    return value;
  }

  bool chainTerminal(bool comp, const bool& value) {
    (void)comp;
    (void)value;
    multiChainTerminalCount++;
    return true;
  }
}

void test_state_set_get_number(void) {
  Variable<void> temperature(Number(21));
  TEST_ASSERT_EQUAL_FLOAT(21.0, (double)temperature.get());

  temperature.set(Number(26));
  TEST_ASSERT_EQUAL_FLOAT(26.0, (double)temperature.get());
}

void test_state_conditional_callback_invocation(void) {
  resetCounters();

  Variable<void> temperature(Number(20), "temperature");
  temperature.addConditional(CMP_GTR, Number(25), &onTooHot);

  temperature.set(Number(24));
  TEST_ASSERT_EQUAL(0, tooHotCount);

  temperature.set(Number(26));
  TEST_ASSERT_EQUAL(1, tooHotCount);
  TEST_ASSERT_TRUE(tooHotLastComp);
  TEST_ASSERT_EQUAL_FLOAT(26.0, (double)tooHotLastValue);

  temperature.set(Number(31));
  TEST_ASSERT_EQUAL(2, tooHotCount);
  TEST_ASSERT_EQUAL_FLOAT(31.0, (double)tooHotLastValue);
}

void test_state_conditional_chaining(void) {
  resetCounters();

  Variable<Number> source(Number(0), "source");
  Variable<Number> chained(Number(0), "chained");

  source.addConditional(CMP_GTR, Number(10), &computeChainValue, &chained);

  source.set(Number(8));
  TEST_ASSERT_EQUAL(0, chainCallbackCount);
  TEST_ASSERT_EQUAL_FLOAT(0.0, (double)chained.get());

  source.set(Number(12));
  TEST_ASSERT_EQUAL(1, chainCallbackCount);
  TEST_ASSERT_TRUE(chainLastComp);
  TEST_ASSERT_EQUAL_FLOAT(12.0, (double)chainLastInput);
  TEST_ASSERT_EQUAL_FLOAT(13.0, (double)chained.get());

  source.set(Number(15));
  TEST_ASSERT_EQUAL(2, chainCallbackCount);
  TEST_ASSERT_EQUAL_FLOAT(16.0, (double)chained.get());
}

void test_state_multichain_bool_result_propagation(void) {
  resetCounters();

  Variable<bool> source(Number(0), "source_to_bool");
  Flag<bool> level1(false, "level1");
  Flag<bool> level2(false, "level2");
  Flag<bool> level3(false, "level3");

  source.addConditional(CMP_GTR, Number(5), &sourceNumberToBool, &level1);
  level1.addConditional(CMP_EQU, true, &chainBoolLevel2, &level2);
  level2.addConditional(CMP_EQU, true, &chainBoolLevel3, &level3);
  level3.addConditional(CMP_EQU, true, &chainTerminal);

  source.set(Number(6));
  TEST_ASSERT_EQUAL(1, multiChainSourceCount);
  TEST_ASSERT_EQUAL_FLOAT(6.0, (double)multiChainSourceLastInput);
  TEST_ASSERT_FALSE(level1.get());
  TEST_ASSERT_FALSE(level2.get());
  TEST_ASSERT_FALSE(level3.get());
  TEST_ASSERT_EQUAL(0, multiChainLevel2Count);
  TEST_ASSERT_EQUAL(0, multiChainLevel3Count);
  TEST_ASSERT_EQUAL(0, multiChainTerminalCount);

  source.set(Number(12));
  TEST_ASSERT_EQUAL(2, multiChainSourceCount);
  TEST_ASSERT_EQUAL_FLOAT(12.0, (double)multiChainSourceLastInput);
  TEST_ASSERT_TRUE(level1.get());
  TEST_ASSERT_TRUE(level2.get());
  TEST_ASSERT_TRUE(level3.get());
  TEST_ASSERT_EQUAL(1, multiChainLevel2Count);
  TEST_ASSERT_EQUAL(1, multiChainLevel3Count);
  TEST_ASSERT_EQUAL(1, multiChainTerminalCount);
}

void setup() {
  delay(2000);

  UNITY_BEGIN();
  RUN_TEST(test_state_set_get_number);
  RUN_TEST(test_state_conditional_callback_invocation);
  RUN_TEST(test_state_conditional_chaining);
  RUN_TEST(test_state_multichain_bool_result_propagation);
  UNITY_END();
}

void loop() {}
