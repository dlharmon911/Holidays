import gravity;

std::int32_t main(std::int32_t argc, char** argv)
{
	std::vector<std::string_view> args(argv, argv + argc);
	std::span<std::string_view> span_args(args);

	return gravity::run(span_args);
}
