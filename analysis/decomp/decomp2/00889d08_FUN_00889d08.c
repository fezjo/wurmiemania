// 00889d08 FUN_00889d08 size=282

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00889d08(int param_1,int param_2,int param_3)

{
  char cVar1;
  
  glPushMatrix();
  glTranslatef();
  cVar1 = *(char *)(param_1 + 0xac);
  if (cVar1 == '\x01') {
    FUN_0087c850(param_2);
  }
  else if (cVar1 == '\x02') {
    FUN_008878b0(param_2,'\0');
  }
  else if (cVar1 == '\x03') {
    if (*(float *)(param_1 + 0xb4) == _DAT_00889e28) {
      FUN_0086ebd0(*(int *)(param_2 + 0x5c),0x404,(int *)PTR_DAT_008c3fa8,0,(int *)PTR_DAT_008c3fa8,
                   (int *)(param_3 + 0x18),(int *)PTR_DAT_008c3ffc);
      FUN_00887a64();
    }
    else {
      glPushMatrix();
      glScalef();
      FUN_0086ebd0(*(int *)(param_2 + 0x5c),0x404,(int *)PTR_DAT_008c3fa8,0,(int *)PTR_DAT_008c3fa8,
                   (int *)(param_3 + 0x18),(int *)PTR_DAT_008c3ffc);
      FUN_00887a64();
      glPopMatrix();
    }
  }
  else {
    FUN_00804914("Assertion failure");
  }
  glPopMatrix();
  return;
}

