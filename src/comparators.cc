#include <comparators.h>
#include <state.h>

#include <debug_fsm.h>

#include <number.h>

using namespace FSM;

template <> ConditionalCallback<bool>::~ConditionalCallback() { if(this->ownsCallbackArgs && this->callbackArgs != nullptr) delete this->callbackArgs; }
template <> ConditionalCallback<Number>::~ConditionalCallback() { if(this->ownsCallbackArgs && this->callbackArgs != nullptr) delete this->callbackArgs; }
template <> ConditionalCallback<fsm_timestamp_t>::~ConditionalCallback() { if(this->ownsCallbackArgs && this->callbackArgs != nullptr) delete this->callbackArgs; }

template <> String FSM::stateToString<bool>(const bool& val) { return val ? _F("true") : _F("false"); }
template <> String FSM::stateToString<Number>(const Number& val) { return val.toString(); }
template <> String FSM::stateToString<fsm_timestamp_t>(const fsm_timestamp_t& val) { return timestampToString(val); }

template <> bool ConditionalCallback<bool>::compare(comparators_t cmp, const bool& val, const bool& ref) {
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

template <> bool ConditionalCallback<Number>::compare(comparators_t cmp, const Number& val, const Number& ref) {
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

template <> bool ConditionalCallback<fsm_timestamp_t>::compare(comparators_t cmp, const fsm_timestamp_t& val, const fsm_timestamp_t& ref) {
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

BangBangConditional::BangBangConditional(const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype) : low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number>(CMP_LES, low, (double)hi < (double)lo) {
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      BP_JSON();
    #else
      String m = _F("New BangBang [");
      m += (unsigned)lo;
      double l = lo;
      m += (unsigned)(((unsigned)(l * 100) - (unsigned)lo) / 100);
      m += ", ";
      m += (unsigned)hi;
      double h = hi;
      m += (unsigned)(((unsigned)(h * 100) - (unsigned)hi) / 100);
      m += ']';
      // FSM_DEBUG_SERIAL.println(m.c_str(), m.length());
      FSM_DEBUG_SERIAL.println(m);
    #endif
  #endif
}

BangBangConditional::BangBangConditional(const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling) : BangBangConditional(lo, hi, (const void*)rising, (const void*)falling, CB_NONE) {  }

BangBangConditional::BangBangConditional(const Number& lo, const Number& hi, cb_none_t cb) : BangBangConditional(lo, hi, (const void*)cb, (const void*)cb, CB_NONE) { }

BangBangConditional::BangBangConditional(const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype) : BangBangConditional(lo, hi, (const void*)cb, (const void*)cb, cbtype) { }

// wITH KEYS

BangBangConditional::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype) : low(Number::minimum(lo, hi)), high(Number::maximum(lo, hi)), rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<Number>(key, CMP_LES, low, (double)hi < (double)lo) {
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      BP_JSON();
    #else
      String m = _F("New BangBang [");
      m += (unsigned)lo;
      double l = lo;
      m += (unsigned)(((unsigned)(l * 100) - (unsigned)lo) / 100);
      m += ", ";
      m += (unsigned)hi;
      double h = hi;
      m += (unsigned)(((unsigned)(h * 100) - (unsigned)hi) / 100);
      m += ']';
      // FSM_DEBUG_SERIAL.println(m.c_str(), m.length());
      FSM_DEBUG_SERIAL.println(m);
    #endif
  #endif
}

BangBangConditional::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling) : BangBangConditional(key, lo, hi, (const void*)rising, (const void*)falling, CB_NONE) {  }

BangBangConditional::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t cb) : BangBangConditional(key, lo, hi, (const void*)cb, (const void*)cb, CB_NONE) { }

BangBangConditional::BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype) : BangBangConditional(key, lo, hi, (const void*)cb, (const void*)cb, cbtype) { }

void BangBangConditional::childCallback(bool comp, const Number& val, const Number& ref) {
  this->state = (ref == this->high);

  const void* fn = this->state ? this->rising : this->falling;
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      BP_JSON(this->state ? _F("BANGCB 1") : _F("BANGCB 0"));
    #else
      String m = _F("BangBang ");
      m += (this->state ? _F("High") : _F("Low"));
      // FSM_DEBUG_SERIAL.println(m.c_str(), m.length());
      FSM_DEBUG_SERIAL.println(m);
    #endif
  #endif

  // state ? comp : !comp;
  // T XOR T = T
  // F XOR T = F
  // T XOR F = F
  // F XOR F = T
  // comp = !(comp ^ this->state);

  bool _  = !(this->invert ^ this->state);

  // Cast void* cb fn pointer to appropriate type and call
  if(fn != nullptr){
    switch(this->callbacktype) {
      case CB_NONE:
        // Called with no args
        ((cb_none_t)fn)();
        break;
      case CB_COMP:
        ((cb_comp_t)fn)(_);
        break;
      case CB_COMPVAL:
        ((cb_compval_t)fn)(_, val);
        break;
      case CB_COMPVALREF:
        ((cb_compvalref_t)fn)(_, val, ref);
        break;
      case CB_COMPVALREFARGS:
        ((cb_compvalrefargs_t)fn)(_, val, ref, this->callbackArgs);
        break;
    }
  }
}

const Number& BangBangConditional::childReference(const Number& val) {
  if (this->state && val <= this->low) {
    this->setComparator(CMP_LES);
    this->triggered = false;
    this->state = false;
  } else if (!this->state && val >= this->high) {
    this->setComparator(CMP_GTR);
    this->triggered = false;
    this->state = true;
  }
  return this->state ? this->high : this->low;
}

void BangBangConditional::callOperator(const Number& val, const Number& ref) {
  bool result = compare(this->comparator, val, ref);
  if(!this->triggered && result) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_F("BANGOP 1"));
      #else
        FSM_DEBUG_SERIAL.println(_F("BangBang Triggered"));
      #endif
    #endif
    this->triggered = true;
    this->executeCallback(val, ref);
  } else if(!result) {
    // Reset
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_F("BANGOP 0"));
      #else
        FSM_DEBUG_SERIAL.println(_F("BangBang Trigger Reset"));
      #endif
    #endif
    this->triggered = false;
  }
}

LatchingConditional::LatchingConditional(const void* rising, const void* falling, callback_type_t cbtype, bool invert) : rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool>(CMP_EQU, !invert, nullptr, cbtype, invert) { } // old args: (CMP_EQU, !invert, invert)

// LatchingConditional::LatchingConditional(void const (* const rising)(void), void const (* const falling)(void), bool invert) : LatchingConditional((const void*)rising, (const void*)falling, CB_NONE, invert) { }

LatchingConditional::LatchingConditional(const void* cb, callback_type_t cbtype, bool invert) : LatchingConditional(cb, cb, cbtype, invert) { }

// LatchingConditional::LatchingConditional(void const (* const cb)(void), bool invert) : LatchingConditional((const void*)cb, CB_NONE, invert) { }

LatchingConditional::LatchingConditional(cb_comp_t rising, cb_comp_t falling, bool invert) : LatchingConditional((const void*)rising, (const void*)falling, CB_COMP, invert) { }
LatchingConditional::LatchingConditional(cb_comp_t cb, bool invert) : LatchingConditional((const void*)cb, CB_COMP, invert) { }

// WITH KEYs

LatchingConditional::LatchingConditional(fsm_key_t key, const void* rising, const void* falling, callback_type_t cbtype, bool invert) : rising(rising), falling(falling), latchcbtype(cbtype), ConditionalCallback<bool>(key, CMP_EQU, !invert, nullptr, cbtype, invert) { } // NOTE: Passing cbtype upward in this manner is of utmost importance

// LatchingConditional::LatchingConditional(fsm_key_t key, void const (* const rising)(void), void (* const falling)(void), bool invert) : LatchingConditional(key, (const void*)rising, (const void*)falling, CB_NONE, invert) { }

LatchingConditional::LatchingConditional(fsm_key_t key, const void* cb, callback_type_t cbtype, bool invert) : LatchingConditional(key, cb, cb, cbtype, invert) { }

// LatchingConditional::LatchingConditional(fsm_key_t key, void const (* const cb)(void), bool invert) : LatchingConditional(key, (const void*)cb, CB_NONE, invert) { }

LatchingConditional::LatchingConditional(fsm_key_t key, cb_comp_t rising, cb_comp_t falling, bool invert) : LatchingConditional(key, (const void*)rising, (const void*)falling, CB_COMP, invert) { }

LatchingConditional::LatchingConditional(fsm_key_t key, cb_comp_t cb, bool invert) : LatchingConditional(key, (const void*)cb, CB_COMP, invert) { }

void LatchingConditional::callOperator(const bool& val, const bool& ref) {
  bool result = compare(this->comparator, val, ref);
  if(!this->triggered && result) {
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_F("LACHOP 1"));
      #else
        FSM_DEBUG_SERIAL.println(_F("Latch Triggered"));
      #endif
    #endif
    this->triggered = true;
    this->executeCallback(val, ref);
  } else if(!result) {
    // Reset
    this->triggered = false;
    #ifdef FSM_DEBUG_SERIAL
      #ifdef FSM_DEBUG_USE_BP
        BP_JSON(_F("LACHOP 0"));
      #else
        FSM_DEBUG_SERIAL.println(_F("Latch Trigger Reset"));
      #endif
    #endif
  }
}

void LatchingConditional::childCallback(bool comp, const bool& val, const bool& ref) {
  this->state = !ref;
  this->triggered = false;

  const void* fn = val ? this->rising : this->falling;
  #ifdef FSM_DEBUG_SERIAL
    #ifdef FSM_DEBUG_USE_BP
      BP_JSON(val ? _F("LATCHCB 1") : _F("LATCHCB 0"));
    #else
      if(val) {
        FSM_DEBUG_SERIAL.println(_F("Latch Set 1"));
      } else {
        FSM_DEBUG_SERIAL.println(_F("Latch Reset 0"));
      }
    #endif
  #endif

  // Cast void* cb fn pointer to appropriate type and call
  if(fn != nullptr){
    switch(this->callbacktype) {
      case CB_NONE:
        // Called with no args
        ((cb_none_t)fn)();
        break;
      case CB_COMP:
        ((cb_comp_t)fn)(comp);
        break;
      case CB_COMPVAL:
        ((cb_compval_t)fn)(comp, val);
        break;
      case CB_COMPVALREF:
        ((cb_compvalref_t)fn)(comp, val, ref);
        break;
      case CB_COMPVALREFARGS:
        ((cb_compvalrefargs_t)fn)(comp, val, ref, this->callbackArgs);
        break;
    }
  }
}

const bool& LatchingConditional::childReference(const bool& val) { return this->state; }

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