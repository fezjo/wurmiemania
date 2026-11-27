// 0083f338 FUN_0083f338 size=34

undefined4 FUN_0083f338(int param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(undefined4 **)(param_1 + 0x178) == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0x178),param_2);
  }
  return uVar1;
}

