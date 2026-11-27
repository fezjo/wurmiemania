// 0083d840 FUN_0083d840 size=449

void FUN_0083d840(int *param_1)

{
  ATOM AVar1;
  undefined4 uVar2;
  int iVar3;
  BOOL BVar4;
  uint uVar5;
  LONG LVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined4 uVar8;
  undefined4 uStack_d8;
  undefined1 *puStack_d4;
  undefined1 *puStack_d0;
  byte *local_c4;
  int local_c0;
  undefined1 local_bc;
  tagWNDCLASSA local_b8;
  undefined1 local_90 [7];
  byte local_89;
  int local_74;
  WNDCLASSA local_6c;
  CHAR local_44 [64];
  
  puStack_d0 = local_44 + 0x40;
  local_c4 = (byte *)0x0;
  puStack_d4 = &LAB_0083da01;
  uStack_d8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_d8;
  (**(code **)(*param_1 + 0x98))(param_1,local_90);
  if ((local_74 == 0) && ((local_89 & 0x40) != 0)) {
    piVar7 = (int *)param_1[1];
    if ((piVar7 != (int *)0x0) && ((*(byte *)(piVar7 + 7) & 2) != 0)) {
      uVar2 = FUN_00803d10(piVar7,(int)PTR_LAB_008364a4);
      if ((char)uVar2 != '\0') {
        local_74 = FUN_00840888(piVar7);
        goto LAB_0083d8ec;
      }
    }
    local_c0 = param_1[2];
    local_bc = 0xb;
    piVar7 = &local_c0;
    uVar2 = 0;
    FUN_00806798((undefined4 *)PTR_PTR_008c3f14,(int *)&local_c4);
    iVar3 = FUN_0080c3e8((int)PTR_DAT_00816994,'\x01',local_c4,uVar2,piVar7);
    FUN_00804350(iVar3);
  }
LAB_0083d8ec:
  param_1[0x5d] = (int)local_6c.lpfnWndProc;
  BVar4 = GetClassInfoA(local_6c.hInstance,local_44,&local_b8);
  if ((BVar4 == 0) || (local_b8.lpfnWndProc != FUN_00836eb0)) {
    if (BVar4 != 0) {
      UnregisterClassA(local_44,local_6c.hInstance);
    }
    local_6c.lpfnWndProc = FUN_00836eb0;
    local_6c.lpszClassName = local_44;
    AVar1 = RegisterClassA(&local_6c);
    if (AVar1 == 0) {
      FUN_0080d93c();
    }
  }
  DAT_008c2b0c = param_1;
  (**(code **)(*param_1 + 0x9c))(param_1,local_90);
  if (param_1[0x60] == 0) {
    FUN_0080d93c();
  }
  uVar5 = GetWindowLongA((HWND)param_1[0x60],-0x10);
  if ((uVar5 & 0x40000000) != 0) {
    LVar6 = GetWindowLongA((HWND)param_1[0x60],-0xc);
    if (LVar6 == 0) {
      SetWindowLongA((HWND)param_1[0x60],-0xc,(LONG)param_1[0x60]);
    }
  }
  FUN_00809550(param_1[0x19]);
  param_1[0x19] = 0;
  FUN_00840b6c((int)param_1);
  uVar8 = 1;
  uVar2 = FUN_00824e5c(param_1[0x1a]);
  FUN_0083b254((int)param_1,0x30,uVar2,uVar8);
  if ((char)param_1[0x17] != '\0') {
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  }
  *in_FS_OFFSET = uStack_d8;
  puStack_d0 = &LAB_0083da08;
  puStack_d4 = (undefined1 *)0x83da00;
  FUN_00804934((int *)&local_c4);
  return;
}

