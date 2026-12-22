#include <stdio.h>

#include "frac.h"
#include "gcf.h"
#include "linefns.h"
#include "plot_console.h"

int main(void)
{
	const short gcf_a = 48;
	const short gcf_b = 18;
	short gcf_result = gcf(gcf_a, gcf_b);
	printf("GCF(%d, %d) = %d\n", gcf_a, gcf_b, gcf_result);

	const char* fraction_a_text = "1/6";
	const char* fraction_b_text = "1/4";

	struct frac fraction_a;
	struct frac fraction_b;
	if (!frac_from_string(fraction_a_text, &fraction_a) || !frac_from_string(fraction_b_text, &fraction_b))
		return 1;

	struct frac fraction_sum = frac_add(fraction_a, fraction_b);
	const char* fraction_a_display = frac_to_string(fraction_a);
	const char* fraction_b_display = frac_to_string(fraction_b);
	const char* fraction_sum_display = frac_to_string(fraction_sum);

	printf("%s + %s = %s\n", fraction_a_display, fraction_b_display, fraction_sum_display);

	const char* line_text[] = {
		"2x+3y=10",
		"y=(-2/3)x+10/3",
		"(y-2)=(-2/3)(x-2)",
		"(2,2) -2/3",
		"(2,2) (-1,4)",
		"(2,2)"
	};
	int num_lines = sizeof(line_text) / sizeof(line_text[0]);
	for (int i = 0; i < num_lines; ++i)
	{
		struct line line = parse_line(line_text[i]);
		if (line.type == LINE_TYPE_NONE)
		{
			printf("Failed to parse line: %s\n", line_text[i]);
			continue;
		}
		printf("Parsed line: %s point: (%s, %s) slope: %s\n", line_text[i], frac_to_string(line.point.x), frac_to_string(line.point.y), frac_to_string(line.slope));
	}

	struct line line = parse_line(line_text[0]);
	plot_line(line);

	return 0;
}
