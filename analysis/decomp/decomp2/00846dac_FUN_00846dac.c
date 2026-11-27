// 00846dac FUN_00846dac size=161

void FUN_00846dac(int param_1)

{
  HBITMAP pHVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_b8 [128];
  RECT *pRVar6;
  undefined4 uVar7;
  RECT local_1c;
  HDC local_c;
  int local_8;
  
  local_8 = param_1;
  local_c = GetDC((HWND)0x0);
  uVar7 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_b8 + 0x8c;
  piVar5 = *(int **)(local_8 + 0x50);
  pHVar1 = CreateCompatibleBitmap(local_c,*(int *)(local_8 + 0x34),*(int *)(local_8 + 0x30));
  FUN_0082aea4(piVar5,pHVar1);
  iVar2 = FUN_0082a298(piVar5,extraout_EDX,extraout_ECX);
  FUN_00825614(*(int **)(iVar2 + 0x14),0);
  uVar3 = (**(code **)(*piVar5 + 0x20))();
  pRVar6 = &local_1c;
  uVar4 = (**(code **)(*piVar5 + 0x2c))();
  FUN_00817c74(0,0,uVar4,&pRVar6->left,uVar3);
  pRVar6 = &local_1c;
  piVar5 = (int *)FUN_0082a298(piVar5,extraout_EDX_00,extraout_ECX_00);
  FUN_008259b8(piVar5,pRVar6);
  *in_FS_OFFSET = uVar7;
  ReleaseDC((HWND)0x0,local_c);
  return;
}

