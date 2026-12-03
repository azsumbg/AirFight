#include "pch.h"
#include "AirFight.h"

// EXCEPTION CLASS ************************

air::EXCEPTION::EXCEPTION(int what_happened) :_what{ what_happened } {};

const wchar_t* air::EXCEPTION::eGet()const
{
	switch (_what)
	{
	case ERR_INDEX:
		return L"Bad index passed to BAG container !";

	case ERR_PTR:
		return L"Bad pointer passed to BAG container !";

	case ERR_PARAM:
		return L"Bad parameter passed to BAG container !";

	case ERR_ITERATOR:
		return L"Bad iterator passed to BAG container !";
	}

	return L"Unknown error occurred in BAG container !";
}

///////////////////////////////////////////

// RANDIT CLASS ***************************

air::RANDIT::RANDIT()
{
	std::random_device rd{};
	std::seed_seq sq{ rd(),rd(), rd(), rd(), rd(), rd(), rd(), rd() };

	twister = new std::mt19937(sq);
}
air::RANDIT::~RANDIT()
{
	if (twister)delete twister;
}

int air::RANDIT::operator() (int min, int max)
{
	if (max < min)return -1;

	std::uniform_int_distribution distr(min, max);

	return distr(*twister);
}
float air::RANDIT::operator() (float min, float max)
{
	if (max < min)return -1.0f;

	std::uniform_real_distribution<float> distr(min, max);

	return distr(*twister);
}

//////////////////////////////////////////

// FADING CLASS ***************************

air::FADING::FADING(assets what, float sx, float sy)
{
	type = what;

	position.left = sx;
	position.right = sx + 32.0f;
	position.top = sy;
	position.bottom = sy + 32.0f;
}

float air::FADING::get_opacity()
{
	--delay;
	if (delay <= 0)
	{
		delay = max_delay;
		opacity -= 0.1f;
		if (opacity < 0)opacity = 0;
	}

	return opacity;
}

//////////////////////////////////////////

// PROTON CLASS **************************

air::PROTON::PROTON(float sx, float sy)
{
	start.x = sx;
	start.y = sy;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.top = start.y;
	rect.right = end.x;
	rect.bottom = end.y;
}
air::PROTON::PROTON(float sx, float sy, float first_width, float first_height)
{
	start.x = sx;
	start.y = sy;

	_width = first_width;
	_height = first_height;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.top = start.y;
	rect.right = end.x;
	rect.bottom = end.y;
}
air::PROTON::PROTON(D2D1_POINT_2F start_point, float first_width, float first_height)
{
	start.x = start_point.x;
	start.y = start_point.y;

	_width = first_width;
	_height = first_height;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.top = start.y;
	rect.right = end.x;
	rect.bottom = end.y;
}

void air::PROTON::set_edges()
{
	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.top = start.y;
	rect.right = end.x;
	rect.bottom = end.y;
}
void air::PROTON::set_width(float new_width)
{
	_width = new_width;
	
	x_rad = _width / 2.0f;
	
	center.x = start.x + x_rad;
	
	end.x = start.x + _width;
	
	rect.right = end.x;
}
void air::PROTON::set_height(float new_height)
{
	_height = new_height;

	y_rad = _height / 2.0f;

	center.y = start.y + y_rad;

	end.y = start.y + _height;

	rect.bottom = end.y;
}
void air::PROTON::new_dims(float new_width, float new_height)
{
	_width = new_width;
	_height = new_height;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.top = start.y;
	rect.right = end.x;
	rect.bottom = end.y;
}

void air::PROTON::set_path(float ex, float ey)
{
	move_sx = start.x;
	move_sy = start.y;

	move_ex = ex;
	move_ey = ey;

	float delta_x = move_ex - move_sx;
	float delta_y = move_ey - move_sy;

	float vec_lenght = (float)(sqrt(pow(delta_x, 2) + pow(delta_y, 2)));

	move_next_x = delta_x / vec_lenght;
	move_next_y = delta_y / vec_lenght;
}

float air::PROTON::get_width()const
{
	return _width;
}
float air::PROTON::get_height()const
{
	return _height;
}

float air::PROTON::get_move_ex()const
{
	return move_ex;
}
float air::PROTON::get_move_ey()const
{
	return move_ey;
}

//////////////////////////////////////////

// FIELD CLASS ***************************

air::FIELD::FIELD(fields _what, float _sx, float _sy) :PROTON(_sx, _sy)
{
	type = _what;

	switch (type)
	{
	case fields::bridge:
		new_dims(1000.0f, 700.0f);
		max_frames = 3;
		frame_delay = 22;
		break;

	case fields::isle:
		new_dims(1000.0f, 700.0f);
		max_frames = 9;
		frame_delay = 7;
		break;

	case fields::river:
		new_dims(1000.0f, 700.0f);
		max_frames = 88;
		frame_delay = 1;
		break;

	case fields::intro:
		new_dims(1000.0f, 800.0f);
		max_frames = 71;
		frame_delay = 1;
		break;

	case fields::pause:
		new_dims(1000.0f, 800.0f);
		max_frames = 16;
		frame_delay = 4;
		break;

	case fields::small_cloud:
		new_dims(120.0f, 63.0f);
		speed = 0.8f;
		break;

	case fields::mid_cloud:
		new_dims(180.0f, 81.0f);
		speed = 0.7f;
		break;

	case fields::big_cloud:
		new_dims(200.0f, 79.0f);
		speed = 0.6f;
		break;
	}

	max_frame_delay = frame_delay;
}

fields air::FIELD::get_type() const
{
	return type;
}

int air::FIELD::get_frame()
{
	--frame_delay;

	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;

		++frame;

		if (frame > max_frames)frame = 0;
	}

	return frame;
}
		
bool air::FIELD::move(dirs to_where, float gear)
{
	if (type == fields::intro || type == fields::pause)return true;

	float my_speed = speed + gear / 10.0f;

	switch (to_where)
	{
	case dirs::left:
		start.x -= my_speed;
		set_edges();
		if (end.x <= -scr_width / 3.0f)return false;
		break;

	case dirs::right:
		start.x += my_speed;
		set_edges();
		if (start.x >= scr_width + scr_width / 3.0f)return false;
		break;

	case dirs::down:
		start.y += my_speed;
		set_edges();
		if (start.y >= 2.0f * _height)return false;
		break;

	case dirs::up:
		start.y -= my_speed;
		set_edges();
		if (end.y <= -_height)return false;
		break;
	}

	return true;
}

void air::FIELD::Release() 
{
	delete this;
}

air::FIELD* air::FIELD::create(fields what, float sx, float sy)
{
	return new FIELD(what, sx, sy);
}

//////////////////////////////////////////

// SHOT CLASS ****************************

air::SHOT::SHOT(ammo _what, float _sx, float _sy, float _ex, float _ey, int _damage) :PROTON(_sx, _sy)
{
	type = _what;
	damage = _damage;

	switch (type)
	{
	case ammo::bomb:
		new_dims(15.0f, 49.0f);
		speed = nature_speed + 0.3f;
		break;

	case ammo::bullet:
		new_dims(15.0f, 15.0f);
		speed = 5.0f;
		break;
	}

	if (type == ammo::bullet)set_path(_ex, _ey);
}

bool air::SHOT::move(float gear)
{
	float my_speed{ speed + gear / 5.0f };

	if (type == ammo::bomb)
	{
		--altitude_delay;

		if (altitude_delay <= 0)
		{
			altitude_delay = max_altitude_delay;
			altitude -= 0.1f;

			float width_specifier{ (rect.right - rect.left) * altitude };
			float height_specifier{ (rect.bottom - rect.top) * altitude };

			end.x = start.x + width_specifier;
			end.y = start.y + height_specifier;
			
			rect.right = end.x;
			rect.bottom = end.y;

			if (altitude <= 0)return false;
		}
	}
	else
	{
		start.x += move_next_x * my_speed;
		start.y += move_next_y * my_speed;

		set_edges();

		if (end.x <= 0 || start.x >= scr_width || end.y <= sky || start.y >= ground)return false;
	}

	return true;
}

ammo air::SHOT::get_type() const
{
	return type;
}

void air::SHOT::Release()
{
	delete this;
}

air::SHOT* air::SHOT::create(ammo what, float sx, float sy, float ex, float ey, int damage_init)
{
	return new SHOT(what, sx, sy, ex, ey, damage_init);
}

//////////////////////////////////////////

// EXPLOSION CLASS ***********************

air::EXPLOSION::EXPLOSION(float _sx, float _sy) :PROTON(_sx, _sy, 100.0f, 114.0f) {};
int air::EXPLOSION::get_frame()
{
	--frame_delay;
	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;
		++frame;
		if (frame > 23)return EXPLOSION_ENDED;
	}

	return frame;
}

void air::EXPLOSION::Release()
{
	delete this;
}

air::EXPLOSION* air::EXPLOSION::create(float sx, float sy)
{
	return new EXPLOSION(sx, sy);
}

///////////////////////////////////////////

// HERO CLASS ****************************

air::HERO::HERO(float sx, float sy) :PROTON(sx, sy, 84.0f, 100.0f) 
{
	set_path(center.x, sky);
};

void air::HERO::set_angle(dirs rotation_dir)
{

	if (rotation_dir == dirs::left)
	{
		fly_angle -= 10.0f;
		if (fly_angle < 0)fly_angle = 360.0f;
	}
	else if (rotation_dir == dirs::right)
	{
		fly_angle += 10.0f;
		if (fly_angle > 360.0f)fly_angle = 0;
	}

	float move_ex_stepping = fly_angle / 360.0f;
	if (fly_angle > 180.0f)move_ex_stepping = (fly_angle - 180.0f) / 360.0f;

	if (fly_angle == 90.0f)move_ex = scr_width;
	else if (fly_angle == 180.0f || fly_angle == 360.0f)move_ex = center.x;
	if (fly_angle == 270.0f)move_ex = 1.0f;
	else
	{
		if (fly_angle > 180.0f)move_ex = center.x * move_ex_stepping;
		else move_ex = scr_width - center.x * move_ex_stepping;
	}

}

float air::HERO::get_angle() const
{
	if (fly_angle >= 360.0f)return 0;

	return fly_angle;
}

int air::HERO::get_frame()
{
	--frame_delay;
	if (frame_delay <= 0)
	{
		frame_delay = 12;
		++frame;
		if (frame > max_frames)frame = 0;
	}

	return frame;
}

void air::HERO::move(float gear)
{
	float my_speed = speed * 10.0f + gear / 5.0f;

	start.x += move_next_x * my_speed;
	start.y += move_next_y * my_speed;
	set_edges();

	if (start.x < 0)
	{
		start.x = 0;
		set_edges();
	}
	if (end.x > scr_width)
	{
		end.x = scr_width;
		start.x = end.x - _width;
		set_edges();
	}
	if (start.y < sky)
	{
		start.y = sky;
		set_edges();
	}
	if (end.y > ground)
	{
		end.y = ground;
		start.y = end.y - _height;
		set_edges();
	}
}

/////////////////////////////////////////

// EVILS CLASS **************************

air::EVILS::EVILS(evils _what, float _sx, float _sy) :PROTON(_sx, _sy)
{
	type = _what;

	switch (type)
	{
	case evils::amphibia:
		new_dims(120.0f, 58.0f);
		speed = 0.6f;
		lifes = 100;
		damage = 10;
		armor = 1;
		max_frames = 5;
		frame_delay = 14;
		attack_delay = 120;
		break;

	case evils::bomber:
		new_dims(100.0f, 152.0f);
		speed = 0.7f;
		lifes = 120;
		damage = 15;
		armor = 1;
		max_frames = 5;
		frame_delay = 14;
		attack_delay = 150;
		break;

	case evils::boss1:
		new_dims(300.0f, 300.0f);
		speed = 0.4f;
		lifes = 250;
		damage = 25;
		armor = 3;
		max_frames = 3;
		frame_delay = 20;
		attack_delay = 180;
		break;

	case evils::boss2:
		new_dims(300.0f, 215.0f);
		speed = 0.4f;
		lifes = 250;
		damage = 25;
		armor = 3;
		max_frames = 1;
		frame_delay = 60;
		attack_delay = 180;
		break;

	case evils::small_fighter:
		new_dims(42.0f, 80.0f);
		speed = 0.9f;
		lifes = 80;
		damage = 5;
		armor = 0;
		max_frames = 9;
		frame_delay = 14;
		attack_delay = 80;
		break;

	case evils::fighter:
		new_dims(76.0f, 90.0f);
		speed = 0.8f;
		lifes = 90;
		damage = 8;
		armor = 1;
		max_frames = 60;
		frame_delay = 1;
		attack_delay = 90;
		break;
	}

	max_attack_delay = attack_delay;
	max_frame_delay = frame_delay;

	float tx{ scr_width + 200.0f};

	if (center.x > scr_width / 2.0f)tx = -scr_width / 3.0f;

	set_path(tx, ground);
	set_fly_angle();
}

void air::EVILS::move(float gear)
{
	float my_speed = speed + gear / 10.0f;

	start.x += move_next_x * my_speed;
	start.y += move_next_y * my_speed;
	set_edges();

	if (start.x <= -scr_width / 3.0f)
	{
		state = states::patrol;

		float tempY{ ground };
		if (center.y > scr_height / 2.0f)tempY = sky;

		set_path(scr_width + scr_width / 3.0f, tempY);
	}
	else if (end.x >= scr_width + scr_width / 3.0f)
	{
		state = states::patrol;

		float tempY{ ground };
		if (center.y > scr_height / 2.0f)tempY = sky;

		set_path(-scr_width / 3.0f, tempY);
	}
	else if (start.y <= sky - 200.0f)
	{
		state = states::patrol;

		float tempx{ scr_width + scr_width / 3.0f };
		if (center.x > scr_width / 2.0f)tempx = -scr_width / 3.0f;

		set_path(tempx, ground + 200.0f);
	}
	else if (end.y >= ground + 200.0f)
	{
		state = states::patrol;

		float tempx{ scr_width + scr_width / 3.0f };
		if (center.x > scr_width / 2.0f)tempx = -scr_width / 3.0f;

		set_path(tempx, sky - 200.0f);
	}
	else
	{
		if (move_ex > move_sx)
		{
			if (move_ey > move_sy)
			{
				if (center.x >= move_ex && center.y >= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey < move_sy)
			{
				if (center.x >= move_ex && center.y <= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey == move_sy)
			{
				if (center.x >= move_ex)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
		}
		else if (move_ex < move_sx)
		{
			if (move_ey > move_sy)
			{
				if (center.x <= move_ex && center.y >= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey < move_sy)
			{
				if (center.x <= move_ex && center.y <= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey == move_sy)
			{
				if (center.x <= move_ex)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
		}
		else if (move_ex == move_sx)
		{
			if (move_ey > move_sy)
			{
				if (center.y >= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey < move_sy)
			{
				if (center.y <= move_ey)
				{
					state = states::patrol;

					float tempX = scr_width;
					float tempY = ground;

					if (center.x > scr_width / 2.0f)tempX = 0;
					if (center.y > scr_height / 2.0f)tempY = sky;

					set_path(tempX, tempY);
				}
			}
			else if (move_ey == move_sy)
			{
				state = states::patrol;

				float tempX = scr_width;
				float tempY = ground;

				if (center.x > scr_width / 2.0f)tempX = 0;
				if (center.y > scr_height / 2.0f)tempY = sky;

				set_path(tempX, tempY);
			}
		}
	}
}

void air::EVILS::set_fly_angle()
{
	float adjanced { 0 };
	float oppos { move_ey - center.y };

	if (move_ex == center.x)
	{
		if (move_ey >= center.y)fly_angle = 0;
		else if (move_ey < center.y)fly_angle = 180.0f;
		return;
	}
	else if (move_ex < center.x)adjanced = center.x - move_ex;
	else if (move_ex > center.x)adjanced = move_ex - center.x;
	
	if (move_ey == center.y)
	{
		if (move_ex == center.x)fly_angle = 0;
		else if (move_ex < center.x)fly_angle = 90.0f;
		else if (move_ex > center.x)fly_angle = 270.0f;

		return;
	}
	else if (move_ey < center.y)oppos = center.y - move_ey;

	fly_angle = std::atan2f(oppos, adjanced) + (180.0f / 3.1415f);
}

float air::EVILS::get_fly_angle() const
{
	return fly_angle;
}

int air::EVILS::get_frame()
{
	--frame_delay;

	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;
		++frame;
		if (frame > max_frames)frame = 0;
	}
	
	return frame;
}

int air::EVILS::attack()
{
	--attack_delay;
	if (attack_delay <= 0)
	{
		attack_delay = max_attack_delay;
		return damage;
	}
	return 0;
}

void air::EVILS::Release()
{
	delete this;
}

air::EVILS* air::EVILS::create(evils what, float sx, float sy)
{
	return new EVILS(what, sx, sy);
}

/////////////////////////////////////////

// FUNCTIONS ***************************

float air::Distance(D2D1_POINT_2F first, D2D1_POINT_2F second)
{
	float a{ (float)(pow(abs(second.x - first.x), 2)) };
	float b{ (float)(pow(abs(second.y - first.y), 2)) };

	return (float)(sqrt(a + b));
}
void air::Sort(BAG<D2D1_RECT_F>& bag, D2D1_POINT_2F ref_point)
{
	if (bag.size() < 2)return;

	bool ok{ false };

	while (!ok)
	{
		ok = true;
		for (size_t i = 0; i < bag.size() - 1; ++i)
		{
			D2D1_POINT_2F bag_center{ D2D1_POINT_2F(bag[i].left + (bag[i].right - bag[i].left) / 2.0f,
				bag[i].top + (bag[i].bottom - bag[i].top) / 2.0f) };
			D2D1_POINT_2F next_bag_center{ D2D1_POINT_2F(bag[i + 1].left + (bag[i + 1].right - bag[i + 1].left) / 2.0f,
				bag[i + 1].top + (bag[i + 1].bottom - bag[i + 1].top) / 2.0f) };

			if (Distance(bag_center, ref_point) > Distance(next_bag_center, ref_point))
			{
				D2D1_RECT_F temp{ bag[i] };

				bag[i] = bag[i + 1];
				bag[i + 1] = temp;

				ok = false;
			}
		}
	}
}
bool air::Intersect(D2D1_RECT_F first, D2D1_RECT_F second)
{
	return (!(first.left >= second.right || first.right <= second.left || first.top >= second.bottom || first.bottom <= 
		second.top));
}

void air::EvilNextMove(EVILS*& evil, BAG<D2D1_RECT_F>& assets, D2D1_POINT_2F hero_center)
{
	if (Distance(evil->center, hero_center) < 100.0f)
	{
		evil->state = states::attack;
		evil->set_path(hero_center.x, hero_center.y);
		evil->set_fly_angle();
		return;
	}
	else if (!assets.empty())
	{
		Sort(assets, evil->center);
		
		D2D1_POINT_2F asset_center{ D2D1_POINT_2F(assets[0].left + (assets[0].right - assets[0].left) / 2.0f,
			assets[0].top + (assets[0].bottom - assets[0].top) / 2.0f) };
		
		evil->set_path(asset_center.x, asset_center.y);
		evil->set_fly_angle();
		evil->state = states::move;
	}
	else if (evil->state == states::attack)
	{
		if (scr_width / 2.0f > evil->center.x)
		{
			if (scr_height / 2.0f > evil->center.y)
			{
				float tempX = scr_width;
				float tempY = ground;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f < evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = scr_width;
				float tempY = sky;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f == evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = scr_width;
				float tempY = evil->center.y;

				evil->set_path(tempX, tempY);
			}
		}
		else if (scr_width / 2.0f < evil->center.x)
		{
			if (scr_height / 2.0f > evil->center.y)
			{
				float tempX = 0;
				float tempY = ground;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f < evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = 0;
				float tempY = sky;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f == evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = 0;
				float tempY = evil->center.y;

				evil->set_path(tempX, tempY);
			}
		}
		else if (scr_width / 2.0f == evil->center.x)
		{
			if (scr_height / 2.0f > evil->center.y)
			{
				float tempX = scr_width;
				float tempY = evil->center.y;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f < evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = scr_width;
				float tempY = evil->center.y;

				evil->set_path(tempX, tempY);
			}
			else if (scr_height / 2.0f == evil->center.y)
			{
				evil->state = states::patrol;

				float tempX = scr_width;
				float tempY = evil->center.y;

				evil->set_path(tempX, tempY);
			}
		}

		evil->set_fly_angle();
		evil->state = states::patrol;
	}
}