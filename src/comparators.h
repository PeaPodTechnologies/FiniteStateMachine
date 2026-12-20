#ifndef FSM_COMPARATORS_H_
#define FSM_COMPARATORS_H_

#include <number.h>

#define NOP_COMP_BOOL true
#define NOP_COMP_NUMBER false

namespace FSM {
  class CallbackArgs;
  template <typename T, typename R> class State;

  typedef enum {
    CMP_NOP = 0,
    CMP_EQU,
    CMP_NEQ,
    CMP_LES,
    CMP_LEQ,
    CMP_GTR,
    CMP_GEQ,
  } comparators_t;

  // Helper Functions
  const char* parseComparator(const comparators_t& cmp, bool result = true);

  template <typename T> String stateToString(const T& val);

  typedef enum {
    CB_NONE = 0,   // void (* const)(void) - NO ARGS
    CB_COMP,       // void (* const)(bool) - ADD: CONDITION RESULT
    CB_COMPVAL,    // void (* const)(bool, T) - ADD: PASSED VALUE
    CB_COMPVALREF, // void (* const)(bool, T, T) - ADD: REFERENCE VALUE
    CB_COMPVALREFARGS, // void (* const)(bool, T, T, const CallbackArgs*) - ADD: CALLBACK ARGS POINTER
  } callback_type_t;

  // typedef const String fsm_key_t;
  typedef const char* fsm_key_t;

  const fsm_key_t FSM_KEY_NULL = nullptr;

  namespace detail {
    class OwnedKey {
      private:
        String buffer;
        bool present;

      public:
        explicit OwnedKey(fsm_key_t key) : buffer(key != FSM_KEY_NULL ? key : ""), present(key != FSM_KEY_NULL) { }

        operator fsm_key_t() const { return present ? buffer.c_str() : FSM_KEY_NULL; }
    };
  }

  // template <typename A> struct conditional_callbacks_t {
  //   typedef ;
  //   typedef ;
  //   typedef );
  //   typedef void (* const cb_ref_t)(bool comp, A val, A ref);
  //   typedef A (* const cb_getref_t)(void);
  // };

  // TODO: Compound conditionals?

  // CONSTRUCTION: 

  // USE: CONDITION - COMPARISON OF VALUE <TYPE T> TO REFERENCE
  // IF TRUE: EXECUTION

  template <typename T> class Conditional {
    public:
      static bool compare(comparators_t cmp, const T& val, const T& ref);

      bool getInvert() const { return invert; }
      void setInvert(const bool& val) { invert = val; }

      void disable() { disabled = true; }
      void enable() { disabled = false; }

    protected:
      Conditional() : comparator(CMP_NOP), reference(), invert(false), disabled(false) { }
      Conditional(comparators_t cmp, const T& ref, bool invert = false)
        : comparator(cmp), reference(ref), invert(invert), disabled(false) { }

      void setComparator(comparators_t cmp) { comparator = cmp; }

      comparators_t comparator;
      T reference;
      bool invert;
      bool disabled;
  };

  template <typename T, typename R = void> class ConditionalCallback : public Conditional<T> {
    private:
      State<R, R>* chainState;
    public:
      typedef const T& (* cb_getref_t)(const T&);
      typedef R (* const cb_none_t)(void);
      typedef R (* const cb_comp_t)(bool);
      typedef R (* const cb_compval_t)(bool, const T&);
      typedef R (* const cb_compvalref_t)(bool, const T&, const T&);
      typedef R (* const cb_compvalrefargs_t)(bool, const T&, const T&, const CallbackArgs*);

      ~ConditionalCallback();

      /**
       * @param cmp COMPARATOR
       * @param ref REFERENCE VALUE <TYPE T>
       * @param cb CALLBACK FUNCTION POINTER (CAST TO CONST VOID*)
       * @param cbtype CALLBACK TYPE - dictates argument set, cb pointer recast
       * REFERENCE UPDATOR (OPTIONAL)
       **/
      // const char* key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, State<R, R>* chainState = nullptr, const T&(* const getReference)(const T&) = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);

      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t  cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);

      ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, State<R, R>* chainState = nullptr, const T&(* const getReference)(const T&) = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);

      ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t  cb, bool invert, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, State<R, R>* chainState = nullptr, cb_getref_t getReference = nullptr);

      ConditionalCallback<T>& operator=(ConditionalCallback<T> const& other);

      void operator()(const T& val);
      void operator()(const T& val, const T& ref);

      void enable(const T& val);

      fsm_key_t getKey() const { return this->key; }

    protected:
      // NO CALLBACK - ASSUMES childCallback is implemented
      ConditionalCallback(comparators_t cmp, const T& ref, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference = nullptr);

      detail::OwnedKey key;

      // FALLBACKS FOR FUNCPOINTERS
      virtual R childCallback(bool comp, const T& val, const T& ref); // NOP
      virtual const T& childReference(const T& val); // NOP

      // PROPERTIES

      virtual void callOperator(const T& val, const T& ref);

      const void* callback;
      const CallbackArgs* callbackArgs = nullptr;
      const bool ownsCallbackArgs = false;

      const callback_type_t callbacktype;

      const cb_getref_t getReference = nullptr;

      void executeCallback(const T& val, const T& ref);
  };

  /**
   * @param T type of the two values to be compared
  */
  template <typename T> class ConditionalCallback<T, void> : public Conditional<T> {
    public:
      typedef const T& (* cb_getref_t)(const T&);
      typedef void (* const cb_none_t)(void);
      typedef void (* const cb_comp_t)(bool);
      typedef void (* const cb_compval_t)(bool, const T&);
      typedef void (* const cb_compvalref_t)(bool, const T&, const T&);
      typedef void (* const cb_compvalrefargs_t)(bool, const T&, const T&, const CallbackArgs*);

      ~ConditionalCallback();
      
      /**
       * @param cmp COMPARATOR
       * @param ref REFERENCE VALUE <TYPE T>
       * @param cb CALLBACK FUNCTION POINTER (CAST TO CONST VOID*)
       * @param cbtype CALLBACK TYPE - dictates argument set, cb pointer recast
       * REFERENCE UPDATOR (OPTIONAL)
       **/
      // const char* key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, const T&(* const getReference)(const T&) = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, cb_getref_t getReference = nullptr);

      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_none_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalref_t  cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, cb_getref_t getReference = nullptr);

      ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, const T&(* const getReference)(const T&) = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t cb, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs* callbackArgs, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, const CallbackArgs& callbackArgs, cb_getref_t getReference = nullptr);

      ConditionalCallback(comparators_t cmp, const T& ref, const void* cb, callback_type_t cbtype, bool invert, cb_getref_t getReference = nullptr, const CallbackArgs* callbackArgs = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_none_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_comp_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compval_t cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalref_t  cb, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs* callbackArgs, cb_getref_t getReference = nullptr, bool ownsCallbackArgs = false);
      ConditionalCallback(comparators_t cmp, const T& ref, cb_compvalrefargs_t cb, bool invert, const CallbackArgs& callbackArgs, cb_getref_t getReference = nullptr);

      ConditionalCallback<T>& operator=(ConditionalCallback<T> const& other);

      void operator()(const T& val);
      void operator()(const T& val, const T& ref);

      void enable(const T& val);

      fsm_key_t getKey() const { return this->key; }

    protected:
      // NO CALLBACK - ASSUMES childCallback is implemented
      ConditionalCallback(comparators_t cmp, const T& ref, cb_getref_t getReference = nullptr);
      ConditionalCallback(comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, cb_getref_t getReference = nullptr);
      ConditionalCallback(fsm_key_t key, comparators_t cmp, const T& ref, bool invert, cb_getref_t getReference = nullptr);

      detail::OwnedKey key;

      // FALLBACKS FOR FUNCPOINTERS
      virtual void childCallback(bool comp, const T& val, const T& ref); // NOP
      virtual const T& childReference(const T& val); // NOP

      // PROPERTIES

      virtual void callOperator(const T& val, const T& ref);

      const void* callback;
      const CallbackArgs* callbackArgs = nullptr;
      const bool ownsCallbackArgs = false;

      const callback_type_t callbacktype;

      const cb_getref_t getReference = nullptr;

      void executeCallback(const T& val, const T& ref);
  };

  template <typename R = void> class BangBangConditional : public ConditionalCallback<Number, R> {
    private:
      bool state = false;

      // Has the callback been triggered yet?
      bool triggered = false;

      const Number low;
      const Number high;

      const void* rising;
      const void* falling;

      const callback_type_t latchcbtype;

      using cb_none_t = typename ConditionalCallback<Number, R>::cb_none_t;
      using cb_comp_t = typename ConditionalCallback<Number, R>::cb_comp_t;
      using cb_compval_t = typename ConditionalCallback<Number, R>::cb_compval_t;
      using cb_compvalref_t = typename ConditionalCallback<Number, R>::cb_compvalref_t;
      using cb_compvalrefargs_t = typename ConditionalCallback<Number, R>::cb_compvalrefargs_t;

    protected:
      R childCallback(bool comp, const Number& val, const Number& ref) override;
      const Number& childReference(const Number& val) override;
      void callOperator(const Number& val, const Number& ref) override;
    public:
      /**
       * When val < `lo`, callback(true)
       * When val > `hi`, callback(false)
       * `invert` inverts argument value
       * Args are parsed with min/max so that hi > lo
      */
      BangBangConditional(const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling);
      BangBangConditional(const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype);
      BangBangConditional(const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype, State<R, R>* chainState);
      BangBangConditional(const Number& lo, const Number& hi, cb_none_t cb);
      BangBangConditional(const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype);
      BangBangConditional(const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype, State<R, R>* chainState);

      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t rising, cb_none_t falling);
      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype);
      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* rising, const void* falling, callback_type_t cbtype, State<R, R>* chainState);
      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, cb_none_t cb);
      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype);
      BangBangConditional(fsm_key_t key, const Number& lo, const Number& hi, const void* cb, callback_type_t cbtype, State<R, R>* chainState);
  };

  template <typename R = void> class LatchingConditional : public ConditionalCallback<bool, R> {
    private:
      bool state = true;

      // Has the callback been triggered yet?
      bool triggered = false;

      const void* rising;
      const void* falling;

      const callback_type_t latchcbtype;

      using cb_none_t = typename ConditionalCallback<bool, R>::cb_none_t;
      using cb_comp_t = typename ConditionalCallback<bool, R>::cb_comp_t;
      using cb_compval_t = typename ConditionalCallback<bool, R>::cb_compval_t;
      using cb_compvalref_t = typename ConditionalCallback<bool, R>::cb_compvalref_t;
      using cb_compvalrefargs_t = typename ConditionalCallback<bool, R>::cb_compvalrefargs_t;

    protected:
      R childCallback(bool comp, const bool& val, const bool& ref) override;
      const bool& childReference(const bool& val) override;
      void callOperator(const bool& val, const bool& ref) override;
    public:
      LatchingConditional(cb_none_t rising, cb_none_t falling, bool invert = false);
      LatchingConditional(const void* rising, const void* falling, callback_type_t cbtype, bool invert = false);
      LatchingConditional(const void* rising, const void* falling, callback_type_t cbtype, bool invert, State<R, R>* chainState);
      explicit LatchingConditional(cb_none_t cb, bool invert = false);
      LatchingConditional(const void* cb, callback_type_t cbtype, bool invert = false);
      LatchingConditional(const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState);
      
      LatchingConditional(cb_comp_t rising, cb_comp_t falling, bool invert = false);
      explicit LatchingConditional(cb_comp_t cb, bool invert = false);

      LatchingConditional(fsm_key_t key, cb_none_t rising, cb_none_t falling, bool invert = false);
      LatchingConditional(fsm_key_t key, const void* rising, const void* falling, callback_type_t cbtype, bool invert = false);
      LatchingConditional(fsm_key_t key, const void* rising, const void* falling, callback_type_t cbtype, bool invert, State<R, R>* chainState);
      LatchingConditional(fsm_key_t key, cb_none_t cb, bool invert = false);
      LatchingConditional(fsm_key_t key, const void* cb, callback_type_t cbtype, bool invert = false);
      LatchingConditional(fsm_key_t key, const void* cb, callback_type_t cbtype, bool invert, State<R, R>* chainState);

      LatchingConditional(fsm_key_t key, cb_comp_t rising, cb_comp_t falling, bool invert = false);
      LatchingConditional(fsm_key_t key, cb_comp_t cb, bool invert = false);
  };
};

#include <comparators.tpp>

#endif