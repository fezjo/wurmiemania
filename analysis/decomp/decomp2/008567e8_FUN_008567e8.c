// 008567e8 FUN_008567e8 size=82

void FUN_008567e8(int *param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 local_8 [4];
  
  puVar2 = local_8 + 4;
  puVar3 = local_8 + 4;
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) && (*(char *)((int)param_1 + 0x1a6) != '\0')) {
    uVar1 = FUN_0085673c((int *)param_1[0x88],param_2,param_3,(int)(local_8 + 4));
    if (((char)uVar1 == '\0') &&
       ((uVar1 = FUN_0085673c(param_1,extraout_EDX,puVar2,(int)(local_8 + 4)), (char)uVar1 == '\0'
        && (uVar1 = FUN_0085676c((int)param_1,extraout_EDX_00,puVar3,(int)(local_8 + 4)),
           (char)uVar1 == '\0')))) {
      return;
    }
    *(undefined4 *)(param_2 + 0xc) = 1;
  }
  return;
}

