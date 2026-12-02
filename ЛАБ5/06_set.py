def read_set():
    return set(map(int, input().split()))


def even_intersection(a, b):
    return [x for x in sorted(a & b) if x % 2 == 0]


def main():
    a = read_set()
    b = read_set()
    print(*even_intersection(a, b))


main()
