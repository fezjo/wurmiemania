// 00887a64 FUN_00887a64 size=130

void FUN_00887a64(void)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  float afStack_1c [3];
  
  iVar2 = 0xc;
  pbVar3 = &DAT_008c3a40;
  do {
    FUN_00861530((float *)((uint)*pbVar3 * 0xc + 0x8c3950),
                 (float *)((uint)pbVar3[1] * 0xc + 0x8c3950),
                 (float *)((uint)pbVar3[2] * 0xc + 0x8c3950),afStack_1c);
    glNormal3fv();
    glBegin();
    iVar1 = 0;
    do {
      glVertex3fv();
      iVar1 = iVar1 + 1;
    } while (iVar1 != 5);
    glEnd();
    pbVar3 = pbVar3 + 5;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

