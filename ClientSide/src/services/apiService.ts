const API_BASE_URL = 'http://192.168.137.154'; // Robot's IP address

export const turnOnRobot = async (): Promise<void> => {
  try {
    const response = await fetch(`${API_BASE_URL}/turnOn`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
      },
    });
    
    if (!response.ok) {
      throw new Error(`HTTP error! Status: ${response.status}`);
    }
    
    return await response.json();
  } catch (error) {
    console.error('Error turning on robot:', error);
    throw error;
  }
};

export const turnOffRobot = async (): Promise<void> => {
  try {
    const response = await fetch(`${API_BASE_URL}/turnOff`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
      },
    });
    
    if (!response.ok) {
      throw new Error(`HTTP error! Status: ${response.status}`);
    }
    
    return await response.json();
  } catch (error) {
    console.error('Error turning off robot:', error);
    throw error;
  }
};