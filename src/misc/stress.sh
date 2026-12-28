for ((i=1;;++i)); do
    echo $i
    ./gen $i > in
    diff -Z <(./sol < in) <(./brute < in) || break
done
# int main(int argc, char** argv) {
#     mt19937 rng(atoi(argv[1]));
#     auto rnd = [&](int l, int r) {
#         return uniform_int_distribution<int>(l, r)(rng);
#     };
# }
