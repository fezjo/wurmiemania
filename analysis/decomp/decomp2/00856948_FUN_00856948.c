// 00856948 FUN_00856948 size=54

void FUN_00856948(int *param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_1[0x89] == 0) {
    FUN_0083a590(param_1,param_2);
  }
  else {
    uVar1 = FUN_0083b254(param_1[0x89],0xb043,*(undefined4 *)(param_2 + 4),
                         *(undefined4 *)(param_2 + 8));
    *(undefined4 *)(param_2 + 0xc) = uVar1;
  }
  return;
}

