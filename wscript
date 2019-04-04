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
                          '-pthread'])

def build(bld):
    """
    Compiles dependencies and builds executables of the project.
    """

    #TODO: make waf compile files with .hpp extension
    #bld.program(features="cxx cxxprogram",
    #             source='code/S3API.hpp', target='S3API',
    #            name='S3API', export_includes='../../')

    bld(name = 'pt_includes',
        includes = './src',
        export_includes = './src'
    )
    bld(name = 'experiments_includes',
        includes = './experiments',
        export_includes = './experiments'
    )

    bld.recurse('src/pt/dedup')
    bld.recurse('src/pt/generators/block')
    bld.recurse('src/pt/generators/std')
#    bld.recurse('test/experiments')
    bld.recurse('test/pt/unit_test/dedup')
    bld.recurse('test/pt/unit_test/generators/block')
    bld.recurse('test/pt/unit_test/generators/std')
    bld.recurse('experiments/gr_deduplication/binomial_classic_dedup')
    bld.recurse('experiments/gr_deduplication/binomial_gr_dedup')
    bld.recurse('experiments/gr_deduplication/geom_classic_dedup')
    bld.recurse('experiments/gr_deduplication/geom_gr_dedup')
    bld.recurse('experiments/gr_deduplication/uniform_classic_dedup')
    bld.recurse('experiments/gr_deduplication/uniform_gr_dedup')

def test(ctx):
    """
    Runs all the tests.
    """

    ctx.recurse('test/experiments/gr_deduplication')
    ctx.recurse('test/pt/unit_test/dedup')
    ctx.recurse('test/pt/unit_test/generators/block')
    ctx.recurse('test/pt/unit_test/generators/std')

def experiments(ctx):
    """
    Runs all the experiments.
    """

    utils.exec_command(ctx, './build/experiments/gr_deduplication/geom_classic_dedup/geomDedup')
    utils.exec_command(ctx, './build/experiments/gr_deduplication/geom_gr_dedup/geom_GR_Dedup')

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
    utils.delete(ctx, 'resolve_symlinks')
    utils.delete(ctx, 'resolved_dependencies')
    utils.delete(ctx, 'probability-transformations-0.1.tar.bz2')
