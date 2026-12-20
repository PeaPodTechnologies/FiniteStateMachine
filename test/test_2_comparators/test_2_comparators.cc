#include <Arduino.h>
#include <unity.h>

#include <comparators.h>
#include <state.h>

using namespace FSM;

namespace {
  int callbackCompCount = 0;
  bool callbackLastComp = false;
  Number callbackLastVal = Number(0);
  Number callbackLastRef = Number(0);

  int bangBangRisingCount = 0;
  int bangBangFallingCount = 0;
  bool bangBangLastComp = false;

  int latchRisingCount = 0;
  int latchFallingCount = 0;

  void resetCallbackState() {
    callbackCompCount = 0;
    callbackLastComp = false;
    callbackLastVal = Number(0);
    callbackLastRef = Number(0);
  }

  void resetBangBangState() {
    bangBangRisingCount = 0;
    bangBangFallingCount = 0;
    bangBangLastComp = false;
  }

  void resetLatchingState() {
    latchRisingCount = 0;
    latchFallingCount = 0;
  }

  void onConditionalCompValRef(bool comp, const Number& val, const Number& ref) {
    callbackCompCount++;
    callbackLastComp = comp;
    callbackLastVal = val;
    callbackLastRef = ref;
  }

  void onBangBangRising(bool comp) {
    bangBangRisingCount++;
    bangBangLastComp = comp;
  }

  void onBangBangFalling(bool comp) {
    bangBangFallingCount++;
    bangBangLastComp = comp;
  }

  void onLatchRising(bool comp) {
    (void)comp;
    latchRisingCount++;
  }

  void onLatchFalling(bool comp) {
    (void)comp;
    latchFallingCount++;
  }
}

void test_parse_comparator_strings(void) {
  TEST_ASSERT_EQUAL_STRING("==", parseComparator(CMP_EQU, true));
  TEST_ASSERT_EQUAL_STRING("!==", parseComparator(CMP_EQU, false));
  TEST_ASSERT_EQUAL_STRING(">", parseComparator(CMP_GTR, true));
  TEST_ASSERT_EQUAL_STRING("!>", parseComparator(CMP_GTR, false));
}

void test_conditional_compare_specializations(void) {
  TEST_ASSERT_TRUE(Conditional<bool>::compare(CMP_EQU, true, true));
  TEST_ASSERT_TRUE(Conditional<bool>::compare(CMP_NEQ, true, false));
  TEST_ASSERT_TRUE(Conditional<bool>::compare(CMP_GTR, true, false));

  TEST_ASSERT_TRUE(Conditional<Number>::compare(CMP_LES, Number(2), Number(3)));
  TEST_ASSERT_TRUE(Conditional<Number>::compare(CMP_GEQ, Number(4), Number(4)));
  TEST_ASSERT_FALSE(Conditional<Number>::compare(CMP_GTR, Number(2), Number(3)));

  TEST_ASSERT_TRUE(Conditional<fsm_timestamp_t>::compare(CMP_LES, (fsm_timestamp_t)5, (fsm_timestamp_t)6));
  TEST_ASSERT_TRUE(Conditional<fsm_timestamp_t>::compare(CMP_GEQ, (fsm_timestamp_t)9, (fsm_timestamp_t)9));
  TEST_ASSERT_FALSE(Conditional<fsm_timestamp_t>::compare(CMP_NEQ, (fsm_timestamp_t)7, (fsm_timestamp_t)7));
}

void test_conditional_callback_executes_only_on_true(void) {
  resetCallbackState();

  ConditionalCallback<Number> callback(CMP_GTR, Number(10), &onConditionalCompValRef);

  callback(Number(5));
  TEST_ASSERT_EQUAL(0, callbackCompCount);

  callback(Number(11));
  TEST_ASSERT_EQUAL(1, callbackCompCount);
  TEST_ASSERT_TRUE(callbackLastComp);
  TEST_ASSERT_EQUAL_FLOAT(11.0, (double)callbackLastVal);
  TEST_ASSERT_EQUAL_FLOAT(10.0, (double)callbackLastRef);

  callback(Number(15));
  TEST_ASSERT_EQUAL(2, callbackCompCount);
}

void test_bangbang_conditional_hysteresis_edges(void) {
  resetBangBangState();

  BangBangConditional<> conditional(
      Number(10), Number(20),
      (const void*)&onBangBangRising, (const void*)&onBangBangFalling,
      CB_COMP);

  conditional(Number(15));
  TEST_ASSERT_EQUAL(0, bangBangRisingCount);
  TEST_ASSERT_EQUAL(0, bangBangFallingCount);

  conditional(Number(9));
  TEST_ASSERT_EQUAL(0, bangBangRisingCount);
  TEST_ASSERT_EQUAL(1, bangBangFallingCount);
  TEST_ASSERT_TRUE(bangBangLastComp);

  conditional(Number(9));
  TEST_ASSERT_EQUAL(1, bangBangFallingCount);

  conditional(Number(11));
  conditional(Number(25));
  TEST_ASSERT_EQUAL(1, bangBangRisingCount);
  TEST_ASSERT_EQUAL(1, bangBangFallingCount);
  TEST_ASSERT_FALSE(bangBangLastComp);

  conditional(Number(25));
  TEST_ASSERT_EQUAL(1, bangBangRisingCount);

  conditional(Number(19));
  conditional(Number(8));
  TEST_ASSERT_EQUAL(1, bangBangRisingCount);
  TEST_ASSERT_EQUAL(2, bangBangFallingCount);
}

void test_latching_conditional_rising_and_falling(void) {
  resetLatchingState();

  LatchingConditional<> conditional(&onLatchRising, &onLatchFalling, CB_COMP);

  conditional(true);
  TEST_ASSERT_EQUAL(1, latchRisingCount);
  TEST_ASSERT_EQUAL(0, latchFallingCount);

  conditional(true);
  TEST_ASSERT_EQUAL(1, latchRisingCount);

  conditional(false);
  TEST_ASSERT_EQUAL(1, latchRisingCount);
  TEST_ASSERT_EQUAL(1, latchFallingCount);

  conditional(false);
  TEST_ASSERT_EQUAL(1, latchRisingCount);
  TEST_ASSERT_EQUAL(1, latchFallingCount);
}

void setup() {
  delay(2000);

  UNITY_BEGIN();
  RUN_TEST(test_parse_comparator_strings);
  RUN_TEST(test_conditional_compare_specializations);
  RUN_TEST(test_conditional_callback_executes_only_on_true);
  RUN_TEST(test_bangbang_conditional_hysteresis_edges);
  RUN_TEST(test_latching_conditional_rising_and_falling);
  UNITY_END();
}

void loop() {}
