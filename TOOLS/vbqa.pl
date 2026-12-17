#! /usr/bin/perl
# Copyright (C) 2017 Jiabo Li, Brian Duke, and Roy McWeeny
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
# 
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.
# 
########################################################################
#
# Perl script for VB2000 QA
#
# Author:
#
# Jiabo Li
#
# Copyright SciNet Technologies, 2005
#
########################################################################

my $BaseEnergy;
my $BaseCPUTime;
my $TestEnergy;
my $TestCPUTime;
my $TotalTime;

$TotalTime = 0;

if ((! -d "./TESTOUT") || (! -d "./TEMPOUT" )) {
   print "TESTOUT and/or TEMPOUT does not exist!\n";
   exit;
}

foreach $file (example01_h2ovb, example02_h2ocas, example03_h2o86,
example04_c6h6v6, example05_c2h2sp, example06_c2h2bn,
example07_c2h210, example08_c2h412, example09_c2h614,
example10_tmm_t, "example11_tmm_s", example12_etOH,
example13_bzGF14, example14_si4h6, example15_clmecl,
example16_react, example17_h2ocub, example18_h3bovb,
example19_ohloc, example20_h2oloc, example21_c6h6sn,
example22_SCnm, example23_mcsc,
test01_321g, test02_321gs, test03_631g, test04_631gs,
test05_631gsp, test06_631gss, test07_631gsspp,
test08_augccd, test09_ccpvdz, test10_d95, test11_midi,
test12_sto3g, test13_tzvp, test14_v5z, test15_h13
){
  $TestName = $file.".out";
  $BASEFILE = "./TESTOUT/" . $TestName;
  $TESTFILE = "./TEMPOUT/" . $TestName;
  print " Test Report for $TestName \n";
  CompareFinalE_and_TotalTime($BASEFILE,$TESTFILE,$TotalTime);
  $TotalTime = $TotalTime + $TestCPUTime;
}

print " Total time    $TotalTime \n\n";


sub CompareFinalE_and_TotalTime {

  $TestEnergy = 0;
  $TestCPUTime= 0;

  open(BASEFILE,"$BASEFILE");
  $BASEFILE = $_[0];
  open(BASEFILE,"$BASEFILE");

  while (<BASEFILE>) {
    if(/ENERGY AND DIFF/) { $BaseEnergy = substr($_,36,20) }
    if(/TOTAL CPU TIME/) { $BaseCPUTime = substr($_,28,11) }
  }

  close(BASEFILE);

  $TESTFILE = $_[1];
  open(TESTFILE,"$TESTFILE");

  while (<TESTFILE>) {
    if(/ENERGY AND DIFF/) { $TestEnergy = substr($_,36,20) }
    if(/TOTAL CPU TIME/) { $TestCPUTime = substr($_,28,11) }
  }

  close(TESTFILE);

  print " ----------------------------------------------------------------\n";
  print "             Baseline                Test             Status     \n";
  $DeltaEnergy = $TestEnergy-$BaseEnergy;
  $Status      = "OK";
  if(abs($DeltaEnergy) > 0.000002) {$Status = "FAILED"}
  print " Energy  $BaseEnergy   $TestEnergy  $Status \n";
  $DeltaTime = $BaseCPUTime-$TestCPUTime;
  print " CPU time$BaseCPUTime            $TestCPUTime            $DeltaTime \n\n";

}

