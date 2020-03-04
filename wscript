"""
Script for waf build system.
"""

from script.waf import util
from waflib.Tools.compiler_cxx import cxx_compiler

APPNAME = 'probability-transformations'
VERSION = '1.0'

cxx_compiler['linux'] = ['clang++']

def options(ctx):
    """
    Loads project options and needed code modules.
    """

    ctx.load('compiler_cxx')

def configure(ctx):
    """
    Configures Clang C++ compiler options.
    """

    ctx.load('compiler_cxx')
    ctx.env.append_value('CXXFLAGS',
                         ['-std=c++17', '-Wall', '-Werror', '-Wextra',
                          '-pthread', '-fno-omit-frame-pointer',
			              '-fprofile-instr-generate',
                          '-fcoverage-mapping'])
    ctx.env.LINKFLAGS_TEST = ['-fprofile-instr-generate',
                              '-fcoverage-mapping']

def build(bld):
    """
    Compiles dependencies and builds executables of the project.
    """

    bld(name = 'pt_includes',
        includes = './src',
        export_includes = './src'
    )
    bld(name = 'pt_test_includes',
        includes = './test',
        export_includes = './test'
    )

    bld.recurse('benchmark')
    bld.recurse('src')
    bld.recurse('test')

    #build static libraries
    bld.stlib(name = 'pt_stlib',
        features = 'cxx cxxstlib',
        target='pt_stlib',
        lib=['gmp', 'pthread'],
        source=bld.path.ant_glob('src/**/*.cpp'),
        use=['pt_includes']
    )
    bld.stlib(name = 'test_helper_stlib',
        features = 'cxx cxxstlib',
        target='test_helper_stlib',
        source=bld.path.ant_glob(['test/pt/helper/**/*.cpp']),
        lib=['gtest', 'gtest_main'],
        use = ['pt_includes', 'pt_test_includes', 'pt_stlib']
    )
    bld(features='cxx cxxprogram',
        source=bld.path.ant_glob(['test/pt/**/*.cpp'], excl=['test/pt/helper/**/*']),
        target='all_tests',
        lib=['gmp', 'pthread', 'gtest', 'gtest_main', 'gmock'],
        use = ['pt_includes', 'pt_test_includes', 'test_helper_stlib', 'pt_stlib', 'TEST']
    )

def test(ctx):
    """
    Runs all the tests.
    """

    ctx.recurse('test')
    util.exec_command(ctx, './script/coverage.sh')

def lib_test(ctx):
    """
    Runs tests on included libraries.
    """
    ctx.recurse('test/include')


def dist(ctx):
    """
    Creates a compressed archive for distribution.
    """

    ctx.excl = ' **/script/* **/*~ **/*.gch **/.* **/*.swp'
    ctx.files = ctx.path.ant_glob('src/* test/* script/* wscript waf')

def docs(ctx):
    """
    Produces documentation using Doxygen.
    """

    util.exec_command(ctx, 'doxygen Doxyfile')

def distclean(ctx):
    """
    Cleans build files.
    """

    util.delete(ctx, 'build')
    util.delete(ctx, 'build_current')
    util.delete(ctx, 'coverage')
    util.delete(ctx, 'resolve_symlinks')
    util.delete(ctx, 'resolved_dependencies')
    util.delete(ctx, 'probability-transformations-0.2.tar.bz2')
