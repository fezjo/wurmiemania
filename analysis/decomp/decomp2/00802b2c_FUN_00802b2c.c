// 00802b2c FUN_00802b2c size=23

void FUN_00802b2c(void)

{
  float10 in_ST0;
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = ROUND((float10)1.4426950408889634 * in_ST0);
  fVar2 = (float10)f2xm1((float10)1.4426950408889634 * in_ST0 - fVar1);
  fscale((float10)1 + fVar2,fVar1);
  return;
}

