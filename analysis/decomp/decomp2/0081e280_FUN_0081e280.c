// 0081e280 FUN_0081e280 size=695

void FUN_0081e280(int *param_1,int *param_2)

{
  byte *pbVar1;
  undefined1 *puVar2;
  byte bVar3;
  char cVar4;
  int *piVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  undefined4 extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  undefined4 extraout_ECX_05;
  int *extraout_EDX;
  int *extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined1 *puVar10;
  undefined4 *in_FS_OFFSET;
  unkbyte10 in_ST0;
  BSTR pOStackY_30;
  undefined4 *in_stack_ffffffd4;
  LPCWSTR in_stack_ffffffd8;
  undefined2 uVar11;
  undefined2 uVar12;
  byte *local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  
  local_18 = (undefined1 *)((int)register0x00000010 + -4);
  puVar10 = (undefined1 *)((int)register0x00000010 + -4);
  iVar9 = 5;
  do {
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  LOCK();
  uVar8 = 0;
  UNLOCK();
  local_1c = &LAB_0081e57b;
  local_20 = (byte *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_20;
  piVar5 = param_2;
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  if (iRam00000008 == 0) {
    puVar2 = (undefined1 *)((int)register0x00000010 + -4);
    if (*(char *)*puRam00000000 == '\a') {
      piVar5 = (int *)FUN_0081574c(param_2,(undefined4 *)0x0);
      uVar6 = FUN_00803d10(piVar5,(int)PTR_PTR_00817974);
      puVar2 = local_18;
      if (((char)uVar6 != '\0') &&
         (uVar7 = FUN_0081574c(param_2,(undefined4 *)0x0), uVar8 = extraout_ECX,
         piVar5 = extraout_EDX, puVar2 = local_18, (*(byte *)(uVar7 + 0x24) & 4) != 0))
      goto LAB_0081e2f5;
    }
    local_18 = puVar2;
    FUN_0081cc54((undefined4 *)PTR_PTR_008c3f1c);
    uVar8 = extraout_ECX_00;
    piVar5 = extraout_EDX_00;
    puVar2 = local_18;
  }
LAB_0081e2f5:
  local_18 = puVar2;
  pbVar1 = (byte *)*puRam00000000;
  switch((uint)*pbVar1) {
  case 1:
    cVar4 = FUN_0081d170((int)param_1,piVar5,uVar8);
    if (cVar4 == '\a') {
      FUN_0081dbe0((int)param_1,(int *)&local_1c,extraout_ECX_01);
      FUN_0081e0dc(param_2,(undefined4 *)0x0,local_1c);
    }
    else {
      iVar9 = FUN_0081dce0((int)param_1,extraout_EDX_01,extraout_ECX_01);
      FUN_008157c0(param_2,(undefined4 *)0x0,iVar9);
    }
    break;
  case 2:
    bVar3 = FUN_0081d230((int)param_1);
    FUN_008157c0(param_2,(undefined4 *)0x0,(uint)bVar3);
    break;
  case 3:
    FUN_0081dbe0((int)param_1,(int *)&local_20,uVar8);
    uVar8 = FUN_008155f4((char *)pbVar1,local_20);
    FUN_008157c0(param_2,(undefined4 *)0x0,uVar8);
    break;
  case 4:
    FUN_0081dac4((int)param_1,piVar5,uVar8);
    pOStackY_30 = L"凩\x01贀\xe055䖋\xe8fcث";
    FUN_00815d94(param_2,(undefined4 *)0x0,extraout_ECX_02,(float)in_ST0,
                 (float)(BSTR)((unkuint10)in_ST0 >> 0x20),(short)((unkuint10)in_ST0 >> 0x40));
    break;
  case 5:
  case 10:
    uVar11 = 0xe405;
    uVar12 = 0x81;
    FUN_0081ea30((int)param_1,(int *)((int)register0x00000010 + -0x24));
    FUN_00815a94(param_2,(undefined4 *)0x0,(LPCSTR)CONCAT22(uVar12,uVar11));
    break;
  case 6:
    iVar9 = FUN_0081e914((int)param_1,(int)pbVar1);
    FUN_008157c0(param_2,(undefined4 *)0x0,iVar9);
    break;
  case 7:
    cVar4 = FUN_0081d170((int)param_1,piVar5,uVar8);
    if (cVar4 == '\r') {
      FUN_0081ebd0((int)param_1,extraout_EDX_02,extraout_ECX_03);
      FUN_008157c0(param_2,(undefined4 *)0x0,0);
    }
    else if (cVar4 == '\x0e') {
      FUN_0081ebd0((int)param_1,extraout_EDX_02,extraout_ECX_03);
      piVar5 = (int *)FUN_0081574c(param_2,(undefined4 *)0x0);
      FUN_0081d288((int)param_1,piVar5);
    }
    else {
      FUN_0081dbe0((int)param_1,(int *)((int)register0x00000010 + -0x2c),extraout_ECX_03);
      FUN_0081e124((int)param_2,0,in_stack_ffffffd4,(int)puVar10);
    }
    break;
  case 8:
    cVar4 = FUN_0081d170((int)param_1,piVar5,uVar8);
    if (cVar4 == '\r') {
      FUN_0081ebd0((int)param_1,extraout_EDX_03,extraout_ECX_04);
      FUN_00816060(param_2,0,(undefined4 *)&DAT_008c24b8);
    }
    else {
      FUN_0081dbe0((int)param_1,(int *)&pOStackY_30,extraout_ECX_04);
      local_18 = (undefined1 *)(**(code **)(*param_1 + 0x18))(param_1,param_1[6],pOStackY_30);
      if (local_18 != (undefined1 *)0x0) {
        FUN_00816060(param_2,0,&local_18);
      }
    }
    break;
  case 0xb:
    FUN_0081eaec((int)param_1,(BSTR *)((int)register0x00000010 + -0x28),uVar8);
    FUN_00815ba8(param_2,(undefined4 *)0x0,in_stack_ffffffd8);
    break;
  case 0xc:
    FUN_0081e164();
    break;
  case 0xf:
    FUN_0081e1c0((uint)*pbVar1,piVar5,uVar8,(int)register0x00000010 + -4);
    break;
  case 0x10:
    iVar9 = FUN_0081dd4c((int)param_1,piVar5,uVar8);
    FUN_008160c0(param_2,0,extraout_ECX_05,iVar9,extraout_EDX_04);
  }
  *in_FS_OFFSET = local_20;
  local_18 = &LAB_0081e582;
  local_1c = (undefined1 *)0x81e565;
  FUN_00804958((int *)&pOStackY_30,2);
  local_1c = (undefined1 *)0x81e56d;
  FUN_00805040((undefined4 *)((int)register0x00000010 + -0x28));
  local_1c = (undefined1 *)0x81e57a;
  FUN_00804958((int *)((int)register0x00000010 + -0x24),3);
  return;
}

