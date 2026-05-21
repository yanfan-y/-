#include "head.h" 


char text[21];
uint8_t  key_val,key_down,key_up,key_old,lcd_page=0,n_5=1,xuan=0,xuan_old,xuan2=0,suo=0;
uint32_t pwm_val,r37,time1,R=1,K=1,time2,time3,time4,p,p_old,n=0,v_lo,v_ho;
double v,mh=0.0,ml=0.0;





void led_show(uint8_t led,uint8_t mode)
{
	HAL_GPIO_WritePin (GPIOD,GPIO_PIN_2,GPIO_PIN_SET );
	if(mode)
	{
	HAL_GPIO_WritePin (GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_RESET );	
	}
	else
	{
	HAL_GPIO_WritePin (GPIOC,GPIO_PIN_8<<(led-1),GPIO_PIN_SET );			
	}
	
	HAL_GPIO_WritePin (GPIOD,GPIO_PIN_2,GPIO_PIN_RESET );	
}




uint8_t key_scan()
{
	uint8_t temp=0;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_0 )==GPIO_PIN_RESET )   temp=1;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_1 )==GPIO_PIN_RESET )   temp=2;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_2 )==GPIO_PIN_RESET )   temp=3;
	if(HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_0 )==GPIO_PIN_RESET )   temp=4;
	
	if(temp!=0)
	{
		HAL_Delay (50);
		temp=0;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_0 )==GPIO_PIN_RESET )   temp=1;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_1 )==GPIO_PIN_RESET )   temp=2;
	if(HAL_GPIO_ReadPin (GPIOB,GPIO_PIN_2 )==GPIO_PIN_RESET )   temp=3;
	if(HAL_GPIO_ReadPin (GPIOA,GPIO_PIN_0 )==GPIO_PIN_RESET )   temp=4;		
	}
	return temp;
	
}





void key_show()
{
	key_val =key_scan ();
	key_down =key_val &(key_val ^key_old );
	key_up =~key_val &(key_val ^key_old );	
	key_old =key_val ;
	if(key_down ==1)
	{
		lcd_page ++;
		if(lcd_page >2)
		{
			lcd_page =0;
		}
	}
	if(key_down == 2 && lcd_page == 0)
{
    time4 = 0;  // ????,????
}

if(key_down == 2)
{
    if(lcd_page == 0)
    {
        // ======================================
        // ????:?? ???? ?????
        // ======================================
        if(n_5 == 1)  
        {
            xuan++;
            if(xuan > 1)
            {
                xuan = 0;
            }
            
            // ???? ? ????!5 ??????
            n_5 = 0;  
        }
    }
}

// ======================================
// ???/???????,5 ??????
// ======================================
if(n_5 == 0)  
{
    time4++;  // ???????
    
    if(time4 >= 5000)  // 5 ??
    {
        n_5 = 1;       // ??
        time4 = 0;     // ??????
    }
}
//if(key_down ==2&&lcd_page ==0)
//{


//   time4 =0;
//}	
//	
//	
//if(key_down ==2)
//{

//	if(lcd_page ==0)
//	{

//  if(time4 >5000&&n_5==1)
//	{ 
//		xuan++;;
//		n++;
//		if(xuan>1)
//		{
//			xuan=0;
//		}
//		n_5=0;
//	}
//}
//	if(n_5 == 0)  
//{
//    time4++;  // ???????
//    
//    if(time4 >= 5000)  // 5 ??
//    {
//        n_5 = 1;       // ??
//        time4 = 0;     // ??????
//    }
//}
//	else if(time4<=5000)
//	{
//n_5=0;
//	}

	
	
	if(lcd_page ==1)
	{
		xuan2++;
		if(xuan2>1)
		{
			xuan2=0;
		}
	}
	



if(key_down ==3)
{
	if(lcd_page ==1)
	{
		if(xuan2==0)
		{
			R++;
			if(R>10)
			{
				R=1;
			}
		}
		
		if(xuan2==1)
		{
			K++;
			if(K>10)
			{
				K=1;
			}			
		}
	}
	
}
if(key_down ==4)
{	
		if(lcd_page ==0)
	{
    time1=0;
	}

}	

	if(lcd_page ==0)
	{


		if(time1>2000&&key_up ==4)
		{
			suo =1;
		}
		if(time1 <=2000&&key_up==4)
		{
			suo=0;
		}

	}	
		
	if(key_down ==4)
	{
	
	if(lcd_page ==1)
	{
		if(xuan2==0)
		{
			R--;
			if(R<1)
			{
				R=10;
			}
		}
		
		if(xuan2==1)
		{
			K--;
			if(K<1)
			{
				K=10;
			}			
		}
	}
	
}	
		if(xuan==0)
		{
			time3=0;
			v_lo=v;
	TIM2->PSC=200;

			if(v_ho==v&&time3 >2000)
			{			
			if(ml<v)
			{
				ml=v;
			}
			}
				else if(v_lo!=v)
		{
			time3 =0;
		}			
			}

	
		if(xuan==1)
		{
			time2=0;
			v_ho=v;
	TIM2->PSC=100;

			if(v_ho==v&&time2 >2000)
			{
			if(mh<v_ho)
			{
				mh=v_ho;
			}	
		  }
		else if(v_ho!=v)
		{
			time2 =0;
		}			
			}	
	
	
}



void lcd_show()
{
	
	v=(pwm_val *2.0*3.14*R)/(100.0*K);
	if(suo==0)
	{
   if(get_adc(&hadc2) <=1)
	 {
		 p=10;
	 }
	 if(1<get_adc (&hadc2 )&&get_adc (&hadc2 )<=3)
	 {
		 p=((get_adc (&hadc2 )-1)*(75/2))+10;
		 
	 }
	 if(get_adc (&hadc2 )>3)
	 {
		 p=85;
	 }
		p_old =p;
	}
	if(suo==1)
	{
		p=p_old ;
	}
	
	if(lcd_page ==0)
	{	
		xuan_old=xuan;
//		sprintf (text,"       %d       ",n_5);
//	LCD_DisplayStringLine (Line0 ,(uint8_t*)text);
//				sprintf (text,"       %d       ",time4);
//	LCD_DisplayStringLine (Line9 ,(uint8_t*)text);
		xuan2=0;	
	sprintf (text,"        DATA        ");	
	LCD_DisplayStringLine (Line1 ,(uint8_t*)text);
	sprintf (text,"     P=%d%%          ",p);
	LCD_DisplayStringLine (Line4 ,(uint8_t*)text);		
	sprintf (text,"     V=%.1lf         ",v);
	LCD_DisplayStringLine (Line5 ,(uint8_t*)text);				
		if(xuan==0)
		{

	sprintf (text,"     M=L            ");
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);
		
			}

	
		if(xuan==1)
		{

	sprintf (text,"     M=H            ");
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);
		
			}

	
		
	}
	
	if(lcd_page ==1)
	{
	
		LCD_ClearLine (Line5 );
	sprintf (text,"        PARA        ");
	LCD_DisplayStringLine (Line1 ,(uint8_t*)text);	
	sprintf (text,"     R=%d            ",R);
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);
	sprintf (text,"     K=%d            ",K);
	LCD_DisplayStringLine (Line4 ,(uint8_t*)text);		
		
		
		
	}
	
	if(lcd_page ==2)
	{
	sprintf (text,"        RECD        ");
	LCD_DisplayStringLine (Line1 ,(uint8_t*)text);	
	sprintf (text,"     N=%d            ",n);
	LCD_DisplayStringLine (Line3 ,(uint8_t*)text);
	sprintf (text,"     MH=%.1lf       ",mh);
	LCD_DisplayStringLine (Line4 ,(uint8_t*)text);	
	sprintf (text,"     ML=%.1lf       ",ml);
	LCD_DisplayStringLine (Line5 ,(uint8_t*)text);					
		
	}

}




double get_adc(ADC_HandleTypeDef *hadc)
{
	HAL_ADC_Start (hadc);
	uint32_t val=HAL_ADC_GetValue (hadc);
	return 3.3*val/4095.0;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance ==TIM17)
	{
		uint32_t val=HAL_TIM_ReadCapturedValue (&htim17 ,TIM_CHANNEL_1 );
	  TIM17->CNT =0;
   pwm_val =80000000/(80*val);		
	}
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance==TIM3)
	{
		time1 ++;
		time4++;
	}
	if(htim->Instance==TIM4)
	{
		time2 ++;
		time3++;
	}	
}























