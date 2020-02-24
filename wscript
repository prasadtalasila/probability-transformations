"""
Script for waf build system.
"""

from script.waf import util
from waflib.Tools.compiler_cxx import cxx_compiler

APPNAME = 'probability-transformations'
VERSION = '0.2'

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
                          '-pthread', '-fno-omit-frame-pointer',
			              '-fprofile-instr-generate',
                          '-fcoverage-mapping'])
    ctx.env.LINKFLAGS_TEST = ['-fprofile-instr-generate',
                              '-fcoverage-mapping']

def build(bld):
    """
    Compiles dependencies and builds executables of the project.
    """

    bld(name = 'pr_includes',
        includes = './paper_result',
        export_includes = './paper_result'
    )
    bld(name = 'pt_includes',
        includes = './src',
        export_includes = './src'
    )
    bld(name = 'pt_test_includes',
        includes = './test',
        export_includes = './test'
    )

    bld.recurse('benchmark')
    bld.recurse('paper_result')
    bld.recurse('src')
    bld.recurse('test')

    #build static libraries
    bld.stlib(name = 'pt_stlib',
        features = 'cxx cxxstlib',
        target='pt_stlib',
        includes='../src',
        source=bld.path.ant_glob('src/**/*.cpp'),
        use=['pt_includes']
    )
    bld.stlib(name = 'pr_stlib',
        features = 'cxx cxxstlib',
        target='pr_stlib',
        includes='../paper_result',
        source=bld.path.ant_glob(['paper_result/**/*.cpp'],
        excl=['paper_result/**/*driver*.cpp']),
        use=['pt_includes', 'pr_includes', 'aloha_includes', 'pt_stlib']
    )
    bld(features='cxx cxxprogram',
        source=bld.path.ant_glob(['test/**/*.cpp']),
        target='all_tests',
        lib=['gmp'],
        linkflags=['-pthread'],
        cflags=['-z muldefs'],
        use = ['pt_includes', 'pr_includes', 'pt_test_includes', 
                'pt_stlib', 'pr_stlib',
               'gtest', 'gtest_main', 'TEST']
    )

def test(ctx):
    """
    Runs all the tests.
    """

    ctx.recurse('test')
    util.exec_command(ctx, './script/coverage.sh')

def paper_results(ctx):
    """
    Runs all the experiments.
    """

    ctx.recurse('paper_result')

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
