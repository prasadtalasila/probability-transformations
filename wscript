"""
Script for waf build system.
"""

from scripts.waf import utils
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

    #TODO: make waf compile files with .hpp extension
    #bld.program(features="cxx cxxprogram",
    #             source='code/S3API.hpp', target='S3API',
    #            name='S3API', export_includes='../../')
    bld(name = 'paper_results_includes',
        includes = './paper_results',
        export_includes = './paper_results'
    )
    bld(name = 'pt_includes',
        includes = './src',
        export_includes = './src'
    )
    bld(name = 'pt_test_includes',
        includes = './test',
        export_includes = './test'
    )

    bld.recurse('benchmarks')
    bld.recurse('paper_results')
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
        includes='../paper_results',
        source=bld.path.ant_glob(['paper_results/**/*.cpp'],
        excl=['paper_results/**/*driver*.cpp']),
        use=['pt_stlib', 'paper_results_includes', 'aloha_includes']
    )
    bld(features='cxx cxxprogram',
        source=bld.path.ant_glob(['test/**/*.cpp']),
        target='all_tests',
        includes=['include/'],
        lib=['gmp'],
        libpath=['lib'],
        linkflags=['-pthread'],
        cflags=['-z muldefs'],
        use = ['pt_test_includes', 'pt_stlib', 'pr_stlib',
               'gtest', 'gtest_main', 'TEST']
    )

def test(ctx):
    """
    Runs all the tests.
    """

    ctx.recurse('test')
    utils.exec_command(ctx, './scripts/coverage.sh')

def paper_results(ctx):
    """
    Runs all the experiments.
    """

    ctx.recurse('paper_results')

def dist(ctx):
    """
    Creates a compressed archive for distribution.
    """

    ctx.excl = ' **/scripts/* **/*~ **/*.gch **/.* **/*.swp'
    ctx.files = ctx.path.ant_glob('src/* tests/* scripts/* wscript waf')

def docs(ctx):
    """
    Produces documentation using Doxygen.
    """

    utils.exec_command(ctx, 'doxygen Doxyfile')

def distclean(ctx):
    """
    Cleans build files.
    """

    utils.delete(ctx, 'build')
    utils.delete(ctx, 'build_current')
    utils.delete(ctx, 'coverage')
    utils.delete(ctx, 'resolve_symlinks')
    utils.delete(ctx, 'resolved_dependencies')
    utils.delete(ctx, 'probability-transformations-0.2.tar.bz2')
