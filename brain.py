# Artifical intelligence for Biped Robot
import os
import time
import torch
import random
import numpy as np
import torch.nn as nn
from serial import Serial
import torch.optim as optim
import matplotlib.pyplot as plt
import torch.nn.functional as F
import torch.autograd as autograd
from torch.autograd import Variable

# For serial communication with arduino
ser = Serial('COM4', 250000, writeTimeout = 0)
temperature = 7

#Neural Network
class Network(nn.Module):
    #Creating the architecture
    def __init__(self, input_size, nb_action):
        super(Network, self).__init__()
        self.input_size = input_size
        self.nb_action = nb_action
        self.fc1 = nn.Linear(input_size, 30)
        self.fc2 = nn.Linear(30, nb_action)

    #Forward propogation
    def forward(self, state):
        x = F.relu(self.fc1(state))
        q_values = self.fc2(x)
        return q_values


# Implementing experience reply
class ReplayMemory():
    def __init__(self, capacity):
        self.capacity = capacity
        self.memory = []

    def push(self, event):
        self.memory.append(event)
        if len(self.memory) > self.capacity:
            del self.memory[0]

    def sample(self, batch_size):
        samples = zip(*random.sample(self.memory, batch_size))
        # print("\n\n", samples, "\n\n\n\n")
        return map(lambda x: Variable(torch.cat(x,0), requires_grad = True),samples)

#Deep Q learning model
class Dqn():
    def __init__(self, input_size, nb_acion, gamma):
        self.gamma = gamma
        self.reward_window = []
        self.model = Network(input_size, nb_acion)
        self.memory = ReplayMemory(1000)
        self.optimizer = optim.Adam(self.model.parameters(), lr = 0.001)
        self.last_state = torch.Tensor(input_size).unsqueeze(0)
        self.last_action = 0
        self.last_reward = 0

    def select_action(self, state):
        global temperature
        with torch.no_grad():
            probs = F.softmax(self.model(Variable(state))*temperature, dim = 0)
        action = probs.multinomial(1)
        # with torch.no_grad():
        #     outputs = self.model(state)
        # print("<select_action> outputs:", action)
        return action

    def learn(self, batch_state, batch_next_state, batch_reward, batch_action):
        output = self.model(batch_state)

        # To get corresponding action
        output = output.gather(1, batch_action.type(torch.long).unsqueeze(1)).squeeze(1) 
        # print("<Learn> First output:", output)
        next_output = self.model(batch_next_state).detach().max(1)[0]
        # print("<Learn> Next output:",next_output)
        # print("<Learn> Reward:", batch_reward)
        target = batch_reward + self.gamma*next_output
        # print("Target:", target)
        td_loss = F.smooth_l1_loss(output, target)
        self.optimizer.zero_grad()
        td_loss.backward()
        self.optimizer.step()
       

    def update(self, reward, new_orientation):

        new_state = torch.Tensor(new_orientation).float().unsqueeze(0)
        
        action = self.select_action(new_state)
        # print((self.last_state, new_state, torch.Tensor([self.last_action]), torch.Tensor([self.last_reward])))
        self.memory.push((self.last_state, new_state, torch.Tensor([self.last_action]), torch.Tensor([self.last_reward])))
        if len(self.memory.memory) > 10:
            batch_state, batch_next_state, batch_action, batch_reward = self.memory.sample(10)
            self.learn(batch_state, batch_next_state, batch_reward, batch_action)

        self.last_action = action
        self.last_state = new_state
        self.last_reward = reward
        self.reward_window.append(reward)
        if len(self.reward_window) > 1000:
            del self.reward_window[0]
        return action

    # To get the reward curve
    def score(self):
        return sum(self.reward_window)/(len(self.reward_window)+1.)

    # To save the weight values of the neural network
    def save(self):
        torch.save({"state_dict":self.model.state_dict(),
                    "optimizer":self.optimizer.state_dict()},
                   "last_brain.pth")

    # To load the weight values into the neural network 
    def load(self):
        if os.path.isfile("last_brain.pth"):
            print("Loading checkpoint...")
            checkpoint = torch.load("last_brain.pth")
            self.model.load_state_dict(checkpoint["state_dict"])
            self.optimizer.load_state_dict(checkpoint["optimizer"])
            print("Done...")
        else:
            print("No checkpoint found...")


# To get the reward based on the action
def get_reward(data):
    # Range of X axis values
    if data[0] <= 0.95 or data[0] >= 1.10:
        r = -0.1
    # Range of Y axis values
    elif data[1] <= -0.05 or data[0] >= 0.06:
        r = -0.1
    # Range of Z axis values
    elif data[2] <= -0.10 or data[0] >= 0.30:
        r = -0.1
    else:
        r = 0.2
    return r

#Starting the Serial communication with the Arduino Board
def just_listen():
    global ser
    data = ser.readline()
    data = data.decode("UTF-8")
    data = data.replace(";\r\n", '')
    data = data.split()
    signal = list(map(float, data))

    #Data pre-processing
    inverted_signal = [ -x for x in signal ]
    last_signal = signal + inverted_signal

    return last_signal


# Main function
def start_talking():

    global ser
    brain = Dqn(6,12,0.9)
    last_reward = 0
    scores = []
    last_signal = []
    no_runs = 2000
    #For loading the brain
    # a = input("load?")
    # if a == "y":
    #     barin.load()

    print("Establishing ground rules...")
    time.sleep(5)
    

    while no_runs:
        print("Pass #", no_runs)

        # Get accelerometer readings
        last_signal = just_listen()
        # print("Last signal:", last_signal)

        # Call to neural network update
        action = brain.update(last_reward, last_signal)
        # print("Action:", int(action[0][0]))
        action = str(int(action[0][0])) + ";"
        ser.write(action.encode())

        # Update reward and score
        last_reward = get_reward(last_signal[:3])
        print("Reward:", last_reward)
        scores.append(brain.score())
        # print("Scores:", scores)
        no_runs -= 1

    # To plot the reward function 
    plt.plot(scores)
    plt.show()


start_talking()
