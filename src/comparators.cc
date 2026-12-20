#include <comparators.h>
#include <state.h>

#include <debug_fsm.h>

#include <number.h>

using namespace FSM;

template <> String FSM::stateToString<bool>(const bool& val) { return val ? _F("true") : _F("false"); }
template <> String FSM::stateToString<Number>(const Number& val) { return val.toString(); }
template <> String FSM::stateToString<fsm_timestamp_t>(const fsm_timestamp_t& val) { return timestampToString(val); }

template <> bool Conditional<bool>::compare(comparators_t cmp, const bool& val, const bool& ref) {
  bool result = false;
  char ival = (val ? 1 : 0);
  char iref = (ref ? 1 : 0);

  switch(cmp) {
    case CMP_EQU:
      result = (ival == iref);
      break;
    case CMP_NEQ:
      result = !(ival == iref);
      break;
    case CMP_LES:
      result = (ival < iref);
      break;
    case CMP_LEQ:
      result = (ival <= iref);
      break;
    case CMP_GTR:
      result = (ival > iref);
      break;
    case CMP_GEQ:
      result = (ival >= iref);
      break;
    default:
      result = NOP_COMP_BOOL;
      break;
  }
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      String m = _F("CMPFLG ");
      m += stateToString(val);
      m += ' ';
      m += parseComparator(cmp, result);
      m += ' ';
      m += stateToString(ref);
      BP_JSON(m);
    #else
      String m = _F("Flag (");
      m += stateToString(val);
      m += " | ";
      m += (int)ival;
      m += ") ";
      m += parseComparator(cmp, result);
      m += _F(" Ref (");
      m += stateToString(ref);
      m += " | ";
      m += (int)iref;
      m += ')';
      FSM_DEBUG_SERIAL.println(m);
      // Serial.print(">>>");
      // Serial.println(m);
    #endif
  #endif
  return result;
}

template <> bool Conditional<Number>::compare(comparators_t cmp, const Number& val, const Number& ref) {
  if(ref.isNaN()) {
    return true;
  }

  bool result = false;
  switch(cmp) {
    case CMP_EQU:
      result = (val == ref);
      break;
    case CMP_NEQ:
      result = (val != ref);
      break;
    case CMP_LES:
      result = (val < ref);
      break;
    case CMP_LEQ:
      result = (val <= ref);
      break;
    case CMP_GTR:
      result = (val > ref);
      break;
    case CMP_GEQ:
      result = (val >= ref);
      break;
    default:
      result = NOP_COMP_NUMBER;
      break;
  }
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      String m = _F("CMPVAR ");
      m += stateToString(val);
      m += ' ';
      m += parseComparator(cmp, result);
      m += ' ';
      m += stateToString(ref);
      BP_JSON(m);
    #else
      String m = _F("Variable (");
      m += val.toString();
      m += ") ";
      m += parseComparator(cmp, result);
      m += _F(" Ref (");
      m += ref.toString();
      m += ')';
      FSM_DEBUG_SERIAL.println(m);
      // Serial.print(">>>");
      // Serial.println(m);
    #endif
  #endif
  return result;
}

template <> bool Conditional<fsm_timestamp_t>::compare(comparators_t cmp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
  bool result = false;
  switch(cmp) {
    case CMP_EQU:
      result = (val == ref);
      break;
    case CMP_NEQ:
      result = (val != ref);
      break;
    case CMP_LES:
      result = (val < ref);
      break;
    case CMP_LEQ:
      result = (val <= ref);
      break;
    case CMP_GTR:
      result = (val > ref);
      break;
    case CMP_GEQ:
      result = (val >= ref);
      break;
    default:
      result = NOP_COMP_NUMBER;
      break;
  }
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      String m = _F("CMPTIM ");
      m += timestampToString(val);
      m += ' ';
      m += parseComparator(cmp, result);
      m += ' ';
      m += timestampToString(ref);
      BP_JSON(m);
      // BP_JSON(_F("CMPTIM"));
    #else
      String m = _F("Timestamp (");
      m += timestampToString(val);
      m += ") ";
      m += parseComparator(cmp, result);
      m += _F(" Ref (");
      m += timestampToString(ref);
      m += ')';
      FSM_DEBUG_SERIAL.println(m);
      // Serial.print(">>>");
      // Serial.println(m);
    #endif
  #endif
  return result;
}

const char* FSM::parseComparator(const comparators_t& cmp, bool result) {
  switch(cmp) {
    case CMP_EQU:
      return result ? "==" : "!==";
    case CMP_NEQ:
      return result ? "!=" : "!!=";
    case CMP_LES:
      return result ? "<" : "!<";
    case CMP_LEQ:
      return result ? "<=" : "!<=";
    case CMP_GTR:
      return result ? ">" : "!>";
    case CMP_GEQ:
      return result ? ">=" : "!>=";
    default:
      return result ? "??" : "!??";
  }
}