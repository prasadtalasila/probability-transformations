"""
Script for waf build system.
"""

from scripts.waf import utils
from waflib.Tools.compiler_cxx import cxx_compiler

cxx_compiler['linux'] = ['clang++']

def options(ctx):
    """
    Loads project options and needed code modules.
    """

    ctx.load('compiler_cxx')
    #ctx.load('cppcheck', tooldir=waftools.location)

def configure(ctx):
    """
    Configures Clang C++ compiler options.
    """

    ctx.load('compiler_cxx')
    ctx.env.append_value('CXXFLAGS',
                         ['-std=c++17', '-Wall', '-Werror', '-Wextra',
                          '-pthread'])
