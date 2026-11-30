//Test

#include <iostream>
#include "bowling_frame.h"
#include <random>
#include <cstdlib>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;	
}

int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		cout << "Usage: ./a.out <num_players>" << endl;
		return 1;
	}
	
	int num_players = atoi(argv[1]);
	cout << "Player count is: " << num_players << endl;

	Bowling_Frame ** f_array = new Bowling_Frame*[num_players];

	for (int i = 0; i < num_players; ++i)
	{
		Bowling_Frame * f1 = new Bowling_Frame(1);
		Bowling_Frame * prev = f1;
		for (int j = 2; j <= 10; ++j)
		{
			Bowling_Frame * next = new Bowling_Frame(j);
			prev->next_frame(next);
			next->prev_frame(prev);
			prev = next;
		}
		f_array[i] = f1; 
	}

	for (int i = 0; i < num_players; ++i)
	{
		for (int j = 0; j < 30; ++j) 
		{
			f_array[i]->update_scores();
		}
	}

	for (int i = 0; i < num_players; ++i)
	{
		Bowling_Frame * current_frame = f_array[i];
		while (current_frame)
		{
			cout << "Frame " << current_frame->frame_num() << ": " << endl
				 << "Score 1: " << current_frame->score1() << endl
				 << "Score 2: " << current_frame->score2() << endl;

			current_frame = current_frame->next_frame();
		}
		cout << "Total Game Score for player " << (i+1) << ": " << current_game_total(f_array[i]) << endl;
	}

	// Safe memory cleanup loop
	for (int i = 0; i < num_players; ++i)
	{
		delete f_array[i]; // Triggers recursive deletion of all 10 frames
	}
	delete[] f_array; // Frees the player pointer array

	return 0;
}