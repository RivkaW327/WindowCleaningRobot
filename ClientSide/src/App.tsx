import React from 'react';
import { RobotProvider } from './context/RobotContext';
import Layout from './components/Layout';
import './index.css';

function App() {
  return (
    <RobotProvider>
      <Layout />
    </RobotProvider>
  );
}

export default App;