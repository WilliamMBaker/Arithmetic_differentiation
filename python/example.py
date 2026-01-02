from ctypes import cdll, c_int, c_uint16, c_uint32, c_uint64, Structure, POINTER, Array

class number_type(Structure):
	_fields_ = [
		("undefined", c_int),
		("mortal", c_int),
		("immortal", c_int),
		("zombie", c_int)
	]

# Load library
lib = cdll.LoadLibrary("..\\build\\arith_diff_lib.dll")

# Func - generate_primes
lib.generate_primes.restype = c_uint16
lib.generate_primes.argtypes = []

# Func - arithmetic_derivative
lib.arithmetic_derivative.restype = c_uint64
lib.arithmetic_derivative.argtypes = [c_uint64]

# Func - diff_behavior
lib.diff_behavior.restype = c_uint64
lib.diff_behavior.argtypes = [c_uint64, c_uint64, POINTER(number_type)]

# Init
lib.generate_primes()

class DataArray(Array):
    _type_ = c_uint32
    _length_ = 1000

data = DataArray.in_dll(lib, "primes")

for i in range(0,10):
	lib.arithmetic_derivative(i)
	# print(f"{i}: {lib.arithmetic_derivative(i)}")
	# print(f"{data[i]}")
