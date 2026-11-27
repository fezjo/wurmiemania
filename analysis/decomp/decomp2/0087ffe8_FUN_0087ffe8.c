// 0087ffe8 FUN_0087ffe8 size=323

void FUN_0087ffe8(int *param_1,int param_2,char param_3,char param_4)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  undefined1 *puStack_60;
  undefined4 uStack_5c;
  undefined4 *puStack_58;
  undefined4 local_48 [16];
  int *local_8;
  
  local_8 = param_1;
  if ((char)param_1[0x26] == '\0') {
    puStack_58 = (undefined4 *)0x880131;
    FUN_0087ff24(param_1,param_2,param_3,param_4);
    return;
  }
  glPushMatrix();
  if ((char)local_8[0x26] == '\x01') {
    puStack_58 = (undefined4 *)0x880031;
    glLoadMatrixf();
    puStack_58 = *(undefined4 **)(param_2 + 0x10);
    uStack_5c = *(undefined4 *)(param_2 + 0xc);
    puStack_60 = *(undefined1 **)(param_2 + 8);
    puStack_64 = (undefined1 *)0x88003f;
    glTranslatef();
  }
  else if ((char)local_8[0x26] == '\x02') {
    glLoadIdentity();
    puStack_58 = (undefined4 *)0xbf800000;
    uStack_5c = 0x3f800000;
    puStack_60 = (undefined1 *)0x88005a;
    glScalef();
  }
  else {
    FUN_00804914("Assertion failure");
  }
  puStack_58 = (undefined4 *)0x88007c;
  glMultMatrixf();
  puStack_58 = local_48;
  uStack_5c = 0xba6;
  puStack_60 = (undefined1 *)0x88008a;
  glGetFloatv();
  puStack_60 = (undefined1 *)0x88009b;
  FUN_008823a4(*(int *)(local_8[0x17] + 0x4c),local_48);
  puStack_64 = &LAB_00880113;
  uStack_68 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_68;
  puStack_60 = (undefined1 *)(local_48 + 0x11);
  if (param_3 != '\0') {
    if (((*(byte *)(local_8 + 0xf) & 1) == 0) && (*(char *)(param_2 + 0xfc) == '\0')) {
      puStack_60 = (undefined1 *)(local_48 + 0x11);
      (**(code **)(*local_8 + 0x44))(local_8,param_2);
      glCallList();
    }
    else {
      puStack_60 = (undefined1 *)(local_48 + 0x11);
      (**(code **)(*local_8 + 100))(local_8,param_2);
    }
  }
  if (param_4 != '\0') {
    iVar1 = FUN_0087d104((int)local_8);
    (**(code **)(*local_8 + 0x6c))(local_8,0,iVar1 + -1,param_2);
  }
  *in_FS_OFFSET = uStack_68;
  puStack_60 = &DAT_0088011a;
  puStack_64 = (undefined1 *)0x880112;
  FUN_00882400(*(int *)(local_8[0x17] + 0x4c));
  return;
}

