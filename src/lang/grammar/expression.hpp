#pragma once
#include "lang/types.hpp"
#include "lang/grammar/literal.hpp"
#include "lang/grammar/functionCall.hpp"
#include "lang/grammar/access.hpp"
#include "lang/grammar/field.hpp"
#include "lang/runtime/runtime.hpp"

namespace sculptor::lang {

    constexpr auto op_negate = dsl::op(dsl::lit_c<'-'> >> dsl::position);
    constexpr auto op_plus = dsl::op(dsl::lit_c<'+'> >> dsl::position);
	constexpr auto op_minus = dsl::op(dsl::lit_c<'-'> >> dsl::position);
	constexpr auto op_multiply = dsl::op(dsl::lit_c<'*'> >> dsl::position);
	constexpr auto op_divide = dsl::op(dsl::lit_c<'/'> >> dsl::position);
    constexpr auto op_modulo = dsl::op(dsl::lit_c<'%'> >> dsl::position);
    constexpr auto op_power = dsl::op(dsl::lit_c<'^'> >> dsl::position);	

	constexpr auto op_less = dsl::op(dsl::lit_c<'<'> >> dsl::position);
	constexpr auto op_less_inclusive = dsl::op(LEXY_LIT("<=") >> dsl::position);
	constexpr auto op_greater = dsl::op(dsl::lit_c<'>'> >> dsl::position);
	constexpr auto op_greater_inclusive = dsl::op(LEXY_LIT(">=") >> dsl::position);
	constexpr auto op_equals = dsl::op(LEXY_LIT("==") >> dsl::position);
	constexpr auto op_not_equals = dsl::op(LEXY_LIT("!=") >> dsl::position);

	constexpr auto op_not = dsl::op(dsl::lit_c<'!'> >> dsl::position);
	constexpr auto op_and = dsl::op(LEXY_LIT("&&") >> dsl::position);
	constexpr auto op_or = dsl::op(LEXY_LIT("||") >> dsl::position);

    struct expression : lexy::expression_production {

		static constexpr auto atom = [] {
			auto base =
				dsl::p<float_literal>
				| dsl::p<bool_literal>
				| dsl::p<list_literal>
				| dsl::p<function_call>
				| dsl::p<variable_access>
				| dsl::parenthesized(dsl::recurse<expression>);

			return base + dsl::opt(dsl::p<field_list>);
		}();

		struct unary : dsl::prefix_op {
			static constexpr auto op = op_negate / op_not;
			using operand = dsl::atom;
		};

		struct multiplicative : dsl::infix_op_left {
			static constexpr auto op = op_multiply / op_divide / op_modulo / op_power;
			using operand = unary;
		};

		struct additive : dsl::infix_op_left {
			static constexpr auto op = op_plus / op_minus;
			using operand = multiplicative;
		};

		struct comparison : dsl::infix_op_left {
			static constexpr auto op = op_equals / op_not_equals / op_less_inclusive / op_less / op_greater_inclusive / op_greater;
			using operand = additive;
		};

		struct conjunction : dsl::infix_op_left {
			static constexpr auto op = op_and;
			using operand = comparison;
		};

		struct disjunction : dsl::infix_op_left {
			static constexpr auto op = op_or;
			using operand = conjunction;
		};

		using operation = disjunction;

		static constexpr auto value = lexy::callback_with_state<MaybeValue>(
			[](Runtime& runtime, MaybeValue value)                                                                  -> MaybeValue { return value; },
			[](Runtime& runtime, MaybeValue value, lexy::nullopt)                                                   -> MaybeValue { return value; },
			[](Runtime& runtime, MaybeValue value, vector<Field> fields)                                            -> MaybeValue { return runtime.accessFieldList(value, fields); },

			[](Runtime& runtime, lexy::op<op_negate>,                            const char* end, MaybeValue value) -> MaybeValue { return runtime.tryFunctionCall("negate",            {{ "value", value, end - 1, end }}); },
			[](Runtime& runtime, lexy::op<op_not>,                               const char* end, MaybeValue value) -> MaybeValue { return runtime.tryFunctionCall("not",               {{ "value", value, end - 1, end }}); },
            
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_plus>,              const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("add",               {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_minus>,             const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("subtract",          {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_multiply>,          const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("multiply",          {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_divide>,            const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("divide",            {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
            [](Runtime& runtime, MaybeValue lhs, lexy::op<op_modulo>,            const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("modulo",            {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
            [](Runtime& runtime, MaybeValue lhs, lexy::op<op_power>,             const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("pow",               {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_equals>,            const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("equals",            {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_not_equals>,        const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("not_equals",        {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_less>,              const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("less",              {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_less_inclusive>,    const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("less_inclusive",    {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_greater>,           const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("greater",           {{ "lhs", lhs, end - 1, end }, { "rhs", rhs, end - 1, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_greater_inclusive>, const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("greater_inclusive", {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_and>,               const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("and",               {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); },
			[](Runtime& runtime, MaybeValue lhs, lexy::op<op_or>,                const char* end, MaybeValue rhs)   -> MaybeValue { return runtime.tryFunctionCall("or",                {{ "lhs", lhs, end - 2, end }, { "rhs", rhs, end - 2, end }}); }
		);
	};

}