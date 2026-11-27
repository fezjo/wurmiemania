// 008141f4 FUN_008141f4 size=18

undefined4 FUN_008141f4(int param_1,int param_2)

{
  undefined3 uVar2;
  undefined4 uVar1;
  
  if (param_1 < param_2) {
    return 0;
  }
  uVar2 = (undefined3)((uint)param_1 >> 8);
  if (param_2 < param_1) {
    uVar1 = CONCAT31(uVar2,2);
  }
  else {
    uVar1 = CONCAT31(uVar2,1);
  }
  return uVar1;
}

