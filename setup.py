# python setup.py build_ext --inplace
from setuptools import setup, Extension
from Cython.Build import cythonize

extensions = [
    Extension(
        name="simulation_wrapper",
        sources=["wrapper.pyx", "SimulationResult.cpp"],
        language="c++",
        extra_compile_args=["-std=c++17"], # Required for unordered_set and random
    )
]

setup(
    name="SimulationApp",
    ext_modules=cythonize(extensions),
)
