// 0082b92c FUN_0082b92c size=120

void FUN_0082b92c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 auStack_14 [2];
  short local_12;
  ushort local_10;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if ((*(int *)(iVar1 + 8) == 0) && (*(int **)(iVar1 + 0xc) != (int *)0x0)) {
    FUN_0081b86c(*(int **)(iVar1 + 0xc),param_2,param_3,0,0);
    FUN_0081ba78(*(int **)(iVar1 + 0xc),auStack_14,6);
    if (local_12 == 0) {
      local_c = DAT_008c58a4;
    }
    else if (local_12 == 1) {
      FUN_00826b20(*(int **)(iVar1 + 0xc),&local_c,(uint)local_10,(int *)(iVar1 + 0x10),
                   (int *)(param_1 + 0x2c));
    }
    else {
      FUN_00825fcc();
    }
    *(undefined4 *)(iVar1 + 8) = local_c;
  }
  return;
}

